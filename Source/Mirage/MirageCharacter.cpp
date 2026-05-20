// Copyright Epic Games, Inc. All Rights Reserved.

#include "MirageCharacter.h"
#include "MirageProjectile.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/InputSettings.h"
#include "HeadMountedDisplayFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "MotionControllerComponent.h"
#include "XRMotionControllerBase.h" // for FXRMotionControllerBase::RightHandSourceId
#include "Components/AudioComponent.h"
#include "DrawDebugHelpers.h"
#include "Blueprint/UserWidget.h"
#include "GameplayManager.h"
#include "Enemy.h"

DEFINE_LOG_CATEGORY_STATIC(LogFPChar, Warning, All);

//////////////////////////////////////////////////////////////////////////
// AMirageCharacter

AMirageCharacter::AMirageCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);

	// set our turn rates for input
	BaseTurnRate = 45.f;
	BaseLookUpRate = 45.f;

	

	// Create a CameraComponent	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCameraComponent->SetupAttachment(GetCapsuleComponent());
	FirstPersonCameraComponent->SetRelativeLocation(FVector(-39.56f, 1.75f, 64.f)); // Position the camera
	FirstPersonCameraComponent->bUsePawnControlRotation = true;

	GetCapsuleComponent()->SetGenerateOverlapEvents(true);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);

	// Create a mesh component that will be used when being viewed from a '1st person' view (when controlling this pawn)
	Mesh1P = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("CharacterMesh1P"));
	Mesh1P->SetOnlyOwnerSee(true);
	Mesh1P->SetupAttachment(FirstPersonCameraComponent);
	Mesh1P->bCastDynamicShadow = false;
	Mesh1P->CastShadow = false;
	Mesh1P->SetRelativeRotation(FRotator(1.9f, -19.19f, 5.2f));
	Mesh1P->SetRelativeLocation(FVector(-0.5f, -4.4f, -155.7f));

	// Create a gun mesh component
	FP_Gun = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FP_Gun"));
	FP_Gun->SetOnlyOwnerSee(false);			// otherwise won't be visible in the multiplayer
	FP_Gun->bCastDynamicShadow = false;
	FP_Gun->CastShadow = false;
	// FP_Gun->SetupAttachment(Mesh1P, TEXT("GripPoint"));
	FP_Gun->SetupAttachment(Mesh1P);

	fireAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("FireAudioComponent"));
	fireAudioComponent->SetupAttachment(RootComponent); 
	fireAudioComponent->bAutoActivate = false;

	muzzlePoint = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzlePoint"));
	muzzlePoint->SetupAttachment(FP_Gun);
	/*FP_MuzzleLocation = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzleLocation"));
	FP_MuzzleLocation->SetupAttachment(FP_Gun);
	FP_MuzzleLocation->SetRelativeLocation(FVector(0.2f, 48.4f, -10.6f));*/

	// Default offset from the character location for projectiles to spawn
	GunOffset = FVector(100.0f, 0.0f, 10.0f);

	// Note: The ProjectileClass and the skeletal mesh/anim blueprints for Mesh1P, FP_Gun, and VR_Gun 
	// are set in the derived blueprint asset named MyCharacter to avoid direct content references in C++.

	
}

void AMirageCharacter::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();

	//Attach gun mesh component to Skeleton, doing it here because the skeleton is not yet created in the constructor
	FP_Gun->AttachToComponent(Mesh1P, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), TEXT("GripPoint"));

    if(gameplayHUD != nullptr)
	{
		UUserWidget* HUDWidget = CreateWidget<UUserWidget>(GetWorld(), gameplayHUD);
		if(HUDWidget != nullptr)
		{
			HUDWidget->AddToViewport();
		}
	}

	GetMesh1P()->GetAnimInstance()->OnMontageEnded.AddDynamic(this, &AMirageCharacter::HandleOnMontageEnd);

	if (BGM)
	{
		//UGameplayStatics::PlaySound2D(this, BGM, 0.3f);
	}
}

void AMirageCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	GetWorldTimerManager().ClearTimer(fireTimer);
	if (fireAudioComponent && fireAudioComponent->IsPlaying())
		fireAudioComponent->Stop();
}

// Input

void AMirageCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	// set up gameplay key bindings
	check(PlayerInputComponent);

	// Bind jump events
	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);

	//Bind Reload
	PlayerInputComponent->BindAction("Reload", IE_Pressed, this, &AMirageCharacter::Reload);

	// Bind fire event
	PlayerInputComponent->BindAction("Fire", IE_Pressed, this, &AMirageCharacter::StartFire);
	PlayerInputComponent->BindAction("Fire", IE_Released, this, &AMirageCharacter::StopFire);

	PlayerInputComponent->BindAction("Interact", IE_Pressed, this, &AMirageCharacter::Interact);

	// Enable touchscreen input
	EnableTouchscreenMovement(PlayerInputComponent);


	// Bind movement events
	PlayerInputComponent->BindAxis("MoveForward", this, &AMirageCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &AMirageCharacter::MoveRight);

	// We have 2 versions of the rotation bindings to handle different kinds of devices differently
	// "turn" handles devices that provide an absolute delta, such as a mouse.
	// "turnrate" is for devices that we choose to treat as a rate of change, such as an analog joystick
	PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);
	PlayerInputComponent->BindAxis("TurnRate", this, &AMirageCharacter::TurnAtRate);
	PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);
	PlayerInputComponent->BindAxis("LookUpRate", this, &AMirageCharacter::LookUpAtRate);
}

void AMirageCharacter::StartFire()
{
	Fire();
	GetWorldTimerManager().SetTimer(fireTimer, this, &AMirageCharacter::Fire, fireRate, true, 0.0f);
}

void AMirageCharacter::StopFire()
{
	GetWorldTimerManager().ClearTimer(fireTimer);
}

void AMirageCharacter::Fire()
{
	UAnimInstance* animInstanceP = Mesh1P->GetAnimInstance();
	
	if (animInstanceP != nullptr) //or you can use if(animInstance)
	{
		if (currentAmmoInMag != 0 && !isReloading)
		{
			if (reloadMontage != nullptr && shootMontage != nullptr)
			{
				if (!animInstanceP->Montage_IsPlaying(reloadMontage))
				{

					animInstanceP->Montage_Play(shootMontage, 1.f);
					if (fireAudioComponent)
					{
						fireAudioComponent->Play();
					}
					UWorld* const World = GetWorld();
					if (World != nullptr)
					{
						APlayerController* PlayerController = Cast<APlayerController>(GetController());
						const FRotator SpawnRotation = PlayerController->PlayerCameraManager->GetCameraRotation();
						if (muzzlePoint == nullptr)
						{
							UE_LOG(LogTemp, Warning, TEXT("Muzzle point is null"));
							return;
						}
						const FVector muzzleLocation = muzzlePoint->GetComponentLocation();
						const FVector SpawnLocation = muzzlePoint->GetComponentLocation();

						//To ignore player in collision
						FCollisionQueryParams queryParams;
						queryParams.AddIgnoredActor(PlayerController->GetPawn());

						//Line trace, like raycast
						FHitResult hitResult;
						World->LineTraceSingleByChannel(hitResult, SpawnLocation, SpawnLocation + SpawnRotation.Vector() * 3000.f, ECollisionChannel::ECC_Pawn, queryParams);
						//	DrawDebugLine(World, SpawnLocation, SpawnLocation + SpawnRotation.Vector() * 3000.f, FColor::Red, false, 5, 0.5f, 5);

						AEnemy* hitEnemy = Cast<AEnemy>(hitResult.GetActor());
						if(hitEnemy) //trying to cast enemy, if it succeeds, apply damage
						{
							hitEnemy->TakeDamage(damage);
							if (hitEnemy->health <= 0)
							{
								AEnemyManager* enemyManager = Cast<AEnemyManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AEnemyManager::StaticClass()));
								int incrementedScore = 100 + (enemyManager->currentWave * 25); 
								Cast<UGameplayManager>(UGameplayStatics::GetGameInstance(GetWorld()))->playerScore += incrementedScore;

								OnKill.Broadcast(incrementedScore);
							}
						}
						else //play environment impact sound
						{
							if(EnvironmentSounds.Num() > 0)
							{
								int randomIndex = FMath::RandRange(0, EnvironmentSounds.Num() - 1);
								UGameplayStatics::PlaySoundAtLocation(this, EnvironmentSounds[randomIndex], hitResult.ImpactPoint, 0.5f);
							}
						}

						if (muzzleFlash != nullptr)
						{
							UNiagaraFunctionLibrary::SpawnSystemAttached(
								muzzleFlash,
								muzzlePoint,
								NAME_None,
								FVector::ZeroVector,
								FRotator::ZeroRotator, // adjust this until it faces forward
								EAttachLocation::SnapToTarget,
								true
							);
						}
						if (bloodFX != nullptr && hitEnemy)
						{
							UNiagaraFunctionLibrary::SpawnSystemAtLocation(
								this,
								bloodFX,
								hitResult.ImpactPoint,
								hitResult.ImpactNormal.Rotation()
							);
						}

						if (fireShake)
						{
							if (PlayerController)
							{
								PlayerController->ClientStartCameraShake(fireShake, 1.0f);
							}
						}

						currentAmmoInMag--;
					}
					else
					{
						UE_LOG(LogTemp, Warning, TEXT("World is null"));
					}
				}

			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("Montages are null"));
			}
		}
		
		else
		{
			if (!isReloading)
			{
				Reload();
			}
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("animInstanceP is null"));
	}

	
}



void AMirageCharacter::Reload()
{
	if (currentAmmoInMag != maxAmmoPerMag && totalAmmo != 0 && !isReloading)
	{
		UAnimInstance* animInstanceP = Mesh1P->GetAnimInstance();
		if (animInstanceP != nullptr) //or you can use if(animInstance)
		{
			GetWorldTimerManager().ClearTimer(fireTimer); //stop firing when reloading
			animInstanceP->Montage_Play(reloadMontage, 1.f); //play  montage (reload animation)
			isReloading = true;

			FTimerHandle reloadSoundTimer1;
			GetWorld()->GetTimerManager().SetTimer(reloadSoundTimer1, [this]()
				{
					if (!IsValid(this))
					{
						return;
					}
					UGameplayStatics::PlaySound2D(this, ReloadSound1);
				}, 0.5f, false);

			FTimerHandle reloadSoundTimer2;
			GetWorld()->GetTimerManager().SetTimer(reloadSoundTimer2, [this]()
				{
					if (!IsValid(this))
					{
						return;
					}
					UGameplayStatics::PlaySound2D(this, ReloadSound2);
				}, magazineAttachTime, false);
		}
	}
	
}



void AMirageCharacter::TakeDamage(float enemyDamage)
{
	health -= enemyDamage;
	UE_LOG(LogTemp, Display, TEXT("%d"), FMath::RoundToInt(health));

	GetWorld()->GetTimerManager().SetTimer(healthIncreaseTimer, [this]()
		{
			if(!IsValid(this))
			{
				GetWorld()->GetTimerManager().ClearTimer(healthIncreaseTimer);
				return;
			}
			if (health < 100)
			{
				health += 30;
				if (health > 100)
				{
					health = 100;
					GetWorld()->GetTimerManager().ClearTimer(healthIncreaseTimer);
				}
			}
		}, 3.f, true);

	if(health <= 0)
	{
		UE_LOG(LogTemp, Display, TEXT("Player has died."));
	}
}



//void AMirageCharacter::TouchUpdate(const ETouchIndex::Type FingerIndex, const FVector Location)
//{
//	if ((TouchItem.bIsPressed == true) && (TouchItem.FingerIndex == FingerIndex))
//	{
//		if (TouchItem.bIsPressed)
//		{
//			if (GetWorld() != nullptr)
//			{
//				UGameViewportClient* ViewportClient = GetWorld()->GetGameViewport();
//				if (ViewportClient != nullptr)
//				{
//					FVector MoveDelta = Location - TouchItem.Location;
//					FVector2D ScreenSize;
//					ViewportClient->GetViewportSize(ScreenSize);
//					FVector2D ScaledDelta = FVector2D(MoveDelta.X, MoveDelta.Y) / ScreenSize;
//					if (FMath::Abs(ScaledDelta.X) >= 4.0 / ScreenSize.X)
//					{
//						TouchItem.bMoved = true;
//						float Value = ScaledDelta.X * BaseTurnRate;
//						AddControllerYawInput(Value);
//					}
//					if (FMath::Abs(ScaledDelta.Y) >= 4.0 / ScreenSize.Y)
//					{
//						TouchItem.bMoved = true;
//						float Value = ScaledDelta.Y * BaseTurnRate;
//						AddControllerPitchInput(Value);
//					}
//					TouchItem.Location = Location;
//				}
//				TouchItem.Location = Location;
//			}
//		}
//	}
//}

void AMirageCharacter::MoveForward(float Value)
{
	if (Value != 0.0f)
	{
		// add movement in that direction
		AddMovementInput(GetActorForwardVector(), Value);
	}
}

void AMirageCharacter::MoveRight(float Value)
{
	if (Value != 0.0f)
	{
		// add movement in that direction
		AddMovementInput(GetActorRightVector(), Value);
	}
}

void AMirageCharacter::TurnAtRate(float Rate)
{
	// calculate delta for this frame from the rate information
	AddControllerYawInput(Rate * BaseTurnRate * GetWorld()->GetDeltaSeconds());
}

void AMirageCharacter::LookUpAtRate(float Rate)
{
	// calculate delta for this frame from the rate information
	AddControllerPitchInput(Rate * BaseLookUpRate * GetWorld()->GetDeltaSeconds());
}

bool AMirageCharacter::EnableTouchscreenMovement(class UInputComponent* PlayerInputComponent)
{
	if (FPlatformMisc::SupportsTouchInput() || GetDefault<UInputSettings>()->bUseMouseForTouch)
	{
		
		//Commenting this out to be more consistent with FPS BP template.
		//PlayerInputComponent->BindTouch(EInputEvent::IE_Repeat, this, &AMirageCharacter::TouchUpdate);
		return true;
	}
	
	return false;
}

void AMirageCharacter::HandleOnMontageEnd(UAnimMontage* montage, bool bInterrupted)
{
	if (montage == reloadMontage && !bInterrupted)
	{
		if(currentAmmoInMag != maxAmmoPerMag)
		{
			int ammoNeeded = maxAmmoPerMag - currentAmmoInMag;
			if (totalAmmo >= ammoNeeded)
			{
				currentAmmoInMag += ammoNeeded;
				totalAmmo -= ammoNeeded;
			}
			else
			{
				currentAmmoInMag += totalAmmo;
				totalAmmo = 0;
			}
			isReloading = false;
		}
	}
}

void AMirageCharacter::Interact()
{
	if (canInteract)
	{
		UE_LOG(LogTemp, Display, TEXT("Trying to pick ammo"));
		UGameplayManager* gameplayManager = Cast<UGameplayManager>(UGameplayStatics::GetGameInstance(GetWorld()));
		AEnemyManager* enemyManager = Cast<AEnemyManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AEnemyManager::StaticClass()));

		if (gameplayManager && enemyManager)
		{
			if (gameplayManager->playerScore >= (enemyManager->currentWave * 1250))
			{
				totalAmmo += 175;
				UE_LOG(LogTemp, Display, TEXT("Ammo replenished!"));
				hasPickedUpAmmo = true;
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("CANNOT GRAB AMMO, REQUIRED SCORE: %d, CURRENT SCORE: %d"), (enemyManager->currentWave * 1250), gameplayManager->playerScore);
			}
			canInteract = false;
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Gameplay manager or enemy manager is null"));
		}
		
	}
}

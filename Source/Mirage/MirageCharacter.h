// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/Actor.h"
#include "NiagaraFunctionLibrary.h"
#include "Camera/CameraShakeBase.h"
#include "Engine/EngineTypes.h"
#include "Engine/Engine.h"
#include "MirageCharacter.generated.h"


class UInputComponent;
class USkeletalMeshComponent;
class USceneComponent;
class UCameraComponent;
class UMotionControllerComponent;
class UAnimMontage;
class USoundBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnKill, int32, incrementedScore);
UCLASS(config=Game)
class AMirageCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Pawn mesh: 1st person view (arms; seen only by self) */


	/** Gun mesh: 1st person view (seen only by self) */
	UPROPERTY(VisibleDefaultsOnly, Category = Mesh)
	USkeletalMeshComponent* FP_Gun;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;




	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<class UUserWidget> gameplayHUD;

	
public:
	AMirageCharacter();

protected:
	virtual void BeginPlay();

public:
	/** Base turn rate, in deg/sec. Other scaling may affect final turn rate. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Camera)
	float BaseTurnRate;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Mesh, meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* Mesh1P;

	/** Base look up/down rate, in deg/sec. Other scaling may affect final rate. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Camera)
	float BaseLookUpRate;

	/** Gun muzzle's offset from the characters location */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Gameplay)
	FVector GunOffset;

	bool isReloading = false;


	/** Sound to play each time we fire */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Gameplay)
	USoundBase* FireSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	USoundBase* ReloadSound1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	USoundBase* ReloadSound2;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	float magazineAttachTime;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	USoundBase* BGM;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Gameplay, meta = (AllowPrivateAccess = "true"))
	USceneComponent* muzzlePoint;

	/** Whether to use motion controller location for aiming. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	uint8 bUsingMotionControllers : 1;

	//Reload Montage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Animation)
	UAnimMontage* reloadMontage;

	//Shoot Montage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Animation)
	UAnimMontage* shootMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	float fireRate = 0.25f;
	FTimerHandle fireTimer;



	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Audio)
	USoundBase* EmptySound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Audio)
	TArray<USoundBase*> EnvironmentSounds;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = VFX)
	UNiagaraSystem* muzzleFlash;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = VFX)
	UNiagaraSystem* bloodFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	int currentAmmoInMag = 24;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	int maxAmmoPerMag = 24;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	int totalAmmo = 120;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	float damage = 25.f;

	void StartFire();
	void StopFire();

	void Reload();

	void TakeDamage(float enemyDamage);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int health = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Audio)
	UAudioComponent* fireAudioComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	TSubclassOf<UCameraShakeBase> fireShake;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnKill OnKill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ammunition")
	bool canInteract = false;

	void Interact();
	bool hasPickedUpAmmo = false;

protected:
	
	void Fire();


	FTimerHandle healthIncreaseTimer;

	/** Handles moving forward/backward */
	void MoveForward(float Val);

	/** Handles stafing movement, left and right */
	void MoveRight(float Val);

	/**
	 * Called via input to turn at a given rate.
	 * @param Rate	This is a normalized rate, i.e. 1.0 means 100% of desired turn rate
	 */
	void TurnAtRate(float Rate);

	/**
	 * Called via input to turn look up/down at a given rate.
	 * @param Rate	This is a normalized rate, i.e. 1.0 means 100% of desired turn rate
	 */
	void LookUpAtRate(float Rate);

	struct TouchData
	{
		TouchData() { bIsPressed = false;Location=FVector::ZeroVector;}
		bool bIsPressed;
		ETouchIndex::Type FingerIndex;
		FVector Location;
		bool bMoved;
	};

	TouchData	TouchItem;
	
protected:
	// APawn interface
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
	// End of APawn interface

	/* 
	 * Configures input for touchscreen devices if there is a valid touch interface for doing so 
	 *
	 * @param	InputComponent	The input component pointer to bind controls to
	 * @returns true if touch controls were enabled.
	 */
	bool EnableTouchscreenMovement(UInputComponent* InputComponent);

public:

	UFUNCTION()
	void HandleOnMontageEnd(UAnimMontage* montage, bool bInterrupted);



	/** Returns Mesh1P subobject **/
	USkeletalMeshComponent* GetMesh1P() const { return Mesh1P; }
	/** Returns FirstPersonCameraComponent subobject **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }

};


// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy.h"
#include "Kismet/GameplayStatics.h"
#include "MirageCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "BrainComponent.h"
#include "EnemyController.h"

// Sets default values
AEnemy::AEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	GetMesh()->GetAnimInstance()->OnMontageEnded.AddDynamic(this, &AEnemy::HandleOnMontageEnd);

	spawnLocation = GetActorLocation();
//	UE_LOG(LogTemp, Display, TEXT("I am at location: %s"), *GetActorLocation().ToString());

	enemyManager = Cast<AEnemyManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AEnemyManager::StaticClass()));
}

// Called every frame
void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


// Called to bind functionality to input
void AEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AEnemy::Attack()
{
	UAnimInstance* animInstance = GetMesh()->GetAnimInstance();
	if (animInstance && AttackMontage)
	{
		AMirageCharacter* player = Cast<AMirageCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
		if (player->health > 0)
		{
			animInstance->Montage_Play(AttackMontage);
			if (AttackSounds.Num() > 0)
			{
				UGameplayStatics::PlaySoundAtLocation(this, AttackSounds[FMath::RandRange(0, AttackSounds.Num() - 1)], GetActorLocation(), FRotator::ZeroRotator, 0.5f, 1.f, 0.f, nullptr, nullptr);
			}
			player->TakeDamage(damageAmount);
		}
	}
}

void AEnemy::TakeDamage(float damage)
{
	if (!isDead)
	{

		health -= damage;
		if (health <= 0)
		{
			Die();
		}
	}
}

void AEnemy::Die()
{
	isDead = true;
	// Stop all movement
	GetCharacterMovement()->DisableMovement();
	GetCharacterMovement()->StopMovementImmediately();

	enemyManager->killsInCurrentWave++;

	// Disable capsule collision
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Stop the AI
	if (AEnemyController* enemyController = Cast<AEnemyController>(GetController()))
	{
		enemyController->GetBrainComponent()->StopLogic(TEXT("Dead"));
	}

	// Play death montage
	if (AttackMontage) // stop any playing montage first
	{
		GetMesh()->GetAnimInstance()->Montage_Stop(0.f);
	}
	if(DeathSounds.Num() > 0)
	{
		UGameplayStatics::PlaySoundAtLocation(this, DeathSounds[FMath::RandRange(0, DeathSounds.Num() - 1)], GetActorLocation());
		
	}
	UAnimInstance* animInstance = GetMesh()->GetAnimInstance();
	if (animInstance && DeathMontage)
	{
		animInstance->Montage_Play(DeathMontage);
	}

	FTimerHandle hideTimer;
	GetWorldTimerManager().SetTimer(hideTimer, [this]()
		{
			GetMesh()->SetVisibility(false);
		}, 3.f, false);
}

void AEnemy::Reset()
{
	isDead = false;
	health = 100.f;
	inCombat = false;

	// Stop death animation
	UAnimInstance* animInstance = GetMesh()->GetAnimInstance();
	if (animInstance)
		animInstance->Montage_Stop(0.f);

	GetMesh()->SetVisibility(false);



	if (enemyManager->killsInCurrentWave >= enemyManager->currentWaveSize)
	{
		enemyManager->UpdateWaveParameters();
		enemyManager->StartNextWave();
	}
	else
	{
		enemyManager->SpawnMoreEnemies();
	}

}

void AEnemy::HandleOnMontageEnd(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage == DeathMontage)
	{
		Reset();
	}
}


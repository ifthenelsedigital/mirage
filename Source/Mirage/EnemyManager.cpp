// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyManager.h"
#include "Enemy.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "EnemyController.h"
#include "BrainComponent.h"

// Sets default values
AEnemyManager::AEnemyManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}
// Called when the game starts or when spawned
void AEnemyManager::BeginPlay()
{
	Super::BeginPlay();

	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AEnemy::StaticClass(), enemies);

	FTimerHandle timerHandle;
	GetWorld()->GetTimerManager().SetTimer(timerHandle, [&]()
		{
			StartFirstWave();
			ModifyWaveSpeed();
		}, 1.f, false);
	currentWaveSize = firstWaveEnemyCount; //number of kills to complete the first wave
}

void AEnemyManager::StartFirstWave()
{
	if (enemies.Num() > 0)
	{
		FTimerHandle mirageChangeSoundTimer;
		GetWorld()->GetTimerManager().SetTimer(mirageChangeSoundTimer, [this]()
			{
				if (!IsValid(this))
				{
					return;
				}
				UGameplayStatics::PlaySound2D(GetWorld(), mirageChangeSound);
			}, 1.f, false);
		OnWaveChanged.Broadcast(currentWave);
		spawnCount = 0;
		GetWorldTimerManager().SetTimer(
			spawnTimer,
			this,
			&AEnemyManager::SpawnNextEnemy,
			2.f,  
			true  // looping
		);
	}
}

void AEnemyManager::SpawnNextEnemy()
{
	UE_LOG(LogTemp, Warning, TEXT("SpawnNextEnemy called - spawnCount: %d, currentWaveSize: %d, enemies: %d"),spawnCount, currentWaveSize, enemies.Num());
	if (spawnCount >= currentWaveSize || spawnCount >= enemies.Num())
	{
		// All enemies spawned, stop timer
		GetWorldTimerManager().ClearTimer(spawnTimer);
		UE_LOG(LogTemp, Display, TEXT("Stopped the enemy spawn timer"));
		return;
	}

	AEnemy* enemy = Cast<AEnemy>(enemies[spawnCount]);

	enemy->health = 100.f;
	enemy->isDead = false;
	enemy->GetMesh()->SetVisibility(true);
	enemy->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	FVector spawnLoc = spawnLocations[spawnCount % spawnLocations.Num()];
	spawnLoc += FVector(FMath::RandRange(-100.f, 100.f), FMath::RandRange(-100.f, 100.f), 0.f);

	enemy->GetCharacterMovement()->DisableMovement();
	enemy->SetActorEnableCollision(false);
	enemy->SetActorLocation(spawnLoc, false, nullptr, ETeleportType::TeleportPhysics);
	enemy->SetActorEnableCollision(true);
	enemy->GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
	enemy->spawnLocation = spawnLoc;
	enemy->inCombat = true;

	if (AEnemyController* controller = Cast<AEnemyController>(enemy->GetController()))
	{
		controller->GetBrainComponent()->RestartLogic();
	}

	spawnCount++;
}


// Called every frame
void AEnemyManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

//void AEnemyManager::StartFirstWave()
//{
//	if(enemies.Num() > 0)
//	{
//		int spawnCount = 0;
//
//		for (int i = 0; i < enemies.Num(); i++)
//		{
//			if(spawnCount == firstWaveEnemyCount)
//			{
//				break;
//			}
//			else
//			{
//				AEnemy* enemy = Cast<AEnemy>(enemies[i]);
//				
//				//disable collisions temporarily if enemies try to spawn on one another
//				enemy->SetActorEnableCollision(false);
//				FVector spawnLoc = spawnLocations[FMath::RandRange(0, spawnLocations.Num() - 1)];
//
//				// Trace down from above to find exact ground height
//				FHitResult groundHit;
//				FVector traceStart = FVector(spawnLoc.X, spawnLoc.Y, spawnLoc.Z + 500.f);
//				FVector traceEnd = FVector(spawnLoc.X, spawnLoc.Y, spawnLoc.Z - 500.f);
//
//				if (GetWorld()->LineTraceSingleByChannel(groundHit, traceStart, traceEnd, ECC_Visibility))
//				{
//					// Place enemy exactly on ground + capsule half height
//					spawnLoc.Z = groundHit.ImpactPoint.Z + enemy->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
//				}
//
//				enemy->SetActorLocation(spawnLoc, false, nullptr, ETeleportType::TeleportPhysics);
//				enemy->TeleportTo(spawnLoc, enemy->GetActorRotation());
//				enemy->SetActorEnableCollision(true);
//				enemy->spawnLocation = spawnLoc;
//
//				UE_LOG(LogTemp, Display, TEXT("Spawned enemy at location: %s"), *enemy->GetActorLocation().ToString());
//
//				enemy->inCombat = true;
//				spawnCount++;
//			}
//		}
//	}
//}

void AEnemyManager::StartNextWave()
{
	spawnCount = 0;
	killsInCurrentWave = 0;

	GetWorldTimerManager().SetTimer(
		spawnTimer,
		this,
		&AEnemyManager::SpawnNextEnemy,
		2.f,
		true  // looping
	);
	UE_LOG(LogTemp, Display, TEXT("Spawning next wave of enemies"));
	ModifyWaveSpeed();

	OnWaveChanged.Broadcast(currentWave);
	FTimerHandle mirageChangeSoundTimer;
	GetWorld()->GetTimerManager().SetTimer(mirageChangeSoundTimer, [this]()
		{
			if (!IsValid(this))
			{
				return;
			}
			UGameplayStatics::PlaySound2D(GetWorld(), mirageChangeSound);
		}, 1.f, false);
}

void AEnemyManager::UpdateWaveParameters()
{
	currentWave++;
	currentWaveSize += 8;

	if ((maxEnemiesInEnvironment + 4) < enemies.Num())
	{
		maxEnemiesInEnvironment += 4;
	}

	if ((enemyMinSpeed + 50) < 500)
	{
		enemyMinSpeed += 50;
	}
	if((enemyMaxSpeed + 100) < 600)
	{
		enemyMaxSpeed += 100;
	}
}

void AEnemyManager::SpawnMoreEnemies()
{
	//first we need to check if there is a need to spawn
	int neededKills = currentWaveSize - killsInCurrentWave;
	if (neededKills > 0)
	{
		TArray<AActor*> enemiesInCombat = GetEnemiesInCombat();
		if (enemiesInCombat.Num() < neededKills)
		{
			if(enemiesInCombat.Num() < maxEnemiesInEnvironment)
			{
				for (int i = 0; i < enemies.Num(); i++)
				{

					AEnemy* enemy = Cast<AEnemy>(enemies[spawnCount]);
					FVector spawnLoc = spawnLocations[spawnCount % spawnLocations.Num()];
					spawnLoc += FVector(FMath::RandRange(-100.f, 100.f), FMath::RandRange(-100.f, 100.f), 0.f);

					UAnimInstance* animInstance = enemy->GetMesh()->GetAnimInstance();
					if (animInstance)
					{
						animInstance->Montage_Stop(0.f);
					}

					if (AEnemyController* controller = Cast<AEnemyController>(enemy->GetController()))
					{
						controller->GetBrainComponent()->RestartLogic();
					}

					enemy->GetCharacterMovement()->DisableMovement();
					enemy->SetActorEnableCollision(false);
					enemy->SetActorLocation(spawnLoc, false, nullptr, ETeleportType::TeleportPhysics);
					enemy->SetActorEnableCollision(true);
					enemy->GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);

					enemy->spawnLocation = spawnLoc;
					enemy->inCombat = true;

					//above is same as SpawnNextEnemy()

					break;
				}
			}
			
		}
	}
}

TArray<AActor*> AEnemyManager::GetEnemiesInCombat()
{
	TArray<AActor*> enemiesInCombat;
	for (AActor* actor : enemies)
	{
		AEnemy* enemy = Cast<AEnemy>(actor);
		if (enemy && enemy->inCombat)
		{
			enemiesInCombat.Add(enemy);
		}
	}
	return enemiesInCombat;
}

void AEnemyManager::ModifyWaveSpeed()
{
	for (int i = 0; i < enemies.Num(); i++)
	{
		AEnemy* enemy = Cast<AEnemy>(enemies[i]);
		enemy->GetCharacterMovement()->MaxWalkSpeed = FMath::RandRange(enemyMinSpeed, enemyMaxSpeed);
	}
}


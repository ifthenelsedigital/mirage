// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/EngineTypes.h"
#include "Engine/Engine.h"
#include "EnemyManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWaveChanged, int32, waveNumber);
UCLASS()
class MIRAGE_API AEnemyManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEnemyManager();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Management")
	TArray<AActor*> enemies;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Management")
	int firstWaveEnemyCount = 15;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Management")
	int currentWave = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Management")
	TArray<FVector> spawnLocations;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Management")
	int enemyMaxSpeed = 400;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Management")
	int enemyMinSpeed = 250;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Management")
	int maxEnemiesInEnvironment = 25;

	int currentWaveSize;
	int killsInCurrentWave = 0;

	void StartFirstWave();
	void StartNextWave();
	void UpdateWaveParameters();
	void SpawnMoreEnemies();

	TArray<AActor*> GetEnemiesInCombat();
	void ModifyWaveSpeed();

	int spawnCount = 0;
	FTimerHandle spawnTimer;

	void SpawnNextEnemy();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* mirageChangeSound;
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnWaveChanged OnWaveChanged;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};

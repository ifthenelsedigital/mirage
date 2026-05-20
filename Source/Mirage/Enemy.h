// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyManager.h"
#include "Enemy.generated.h"

UCLASS()
class MIRAGE_API AEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemy();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimMontage* DeathMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimMontage* AttackMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	TArray<USoundBase*> AttackSounds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	TArray<USoundBase*> DeathSounds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* damageSound;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float health = 100.f;
	FVector spawnLocation;
	bool inCombat = false;
	bool isDead = false;
	float damageAmount = 10.f;

	void Attack();
	void TakeDamage(float damage);
	void Die();
	void Reset();

	UFUNCTION()
	void HandleOnMontageEnd(UAnimMontage* Montage, bool bInterrupted);

private:
	AEnemyManager* enemyManager;
};

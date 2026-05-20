// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MirageCharacter.h"
#include "Components/SphereComponent.h"
#include "AmmoStation.generated.h"

UCLASS()
class MIRAGE_API AAmmoStation : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AAmmoStation();
	AMirageCharacter* playerRef;

	UPROPERTY(VisibleDefaultsOnly, Category = Mesh)
	UStaticMeshComponent* StationMesh;

	UPROPERTY(VisibleAnywhere, Category = Trigger)
	USphereComponent* sphereComponent;
	UPROPERTY(VisibleAnywhere, Category = Mesh)
	UStaticMeshComponent* displayPlane;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void OnOverlapBegin(UPrimitiveComponent* overlappedComp, AActor* otherActor, UPrimitiveComponent* otherComp, int32 bodyIndex, bool fromSweep, const FHitResult& sweepResult);

	void OnOverlapEnd(UPrimitiveComponent* overlappedComp, AActor* otherActor, UPrimitiveComponent* otherComp, int32 bodyIndex);

};

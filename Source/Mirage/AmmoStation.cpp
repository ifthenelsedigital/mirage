// Fill out your copyright notice in the Description page of Project Settings.


#include "AmmoStation.h"
#include "Components/CapsuleComponent.h"
#include "MirageCharacter.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AAmmoStation::AAmmoStation()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StationMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StationMesh"));
	StationMesh->SetupAttachment(RootComponent);
	StationMesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	displayPlane = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DisplayPlane"));
	displayPlane->SetupAttachment(RootComponent);

}

// Called when the game starts or when spawned
void AAmmoStation::BeginPlay()
{
	Super::BeginPlay();

	playerRef = Cast<AMirageCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
}

// Called every frame
void AAmmoStation::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (playerRef)
	{
		float distance = FVector::Dist(GetActorLocation(), playerRef->GetActorLocation());
		if (distance < 150.f)
		{
			if(!playerRef->hasPickedUpAmmo)
			playerRef->canInteract = true;
		}
		else
		{
			playerRef->canInteract = false;
			if(playerRef->hasPickedUpAmmo)
			{
				playerRef->hasPickedUpAmmo = false;
			}
		}

		FVector direction = playerRef->GetActorLocation() - GetActorLocation();
		FRotator lookRotation = FRotationMatrix::MakeFromZ(direction).Rotator();
		displayPlane->SetWorldRotation(lookRotation);
	}
}

void AAmmoStation::OnOverlapBegin(UPrimitiveComponent* overlappedComp, AActor* otherActor, UPrimitiveComponent* otherComp, int32 bodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	AMirageCharacter* player = Cast<AMirageCharacter>(otherActor);
	UE_LOG(LogTemp, Display, TEXT("OVERLAP BEGIN WITH %s"), *otherActor->GetName());
	if (player)
	{
		player->canInteract = true;
		UE_LOG(LogTemp, Display, TEXT("PLAYER IS HERE"));
	}
}

void AAmmoStation::OnOverlapEnd(UPrimitiveComponent* overlappedComp, AActor* otherActor, UPrimitiveComponent* otherComp, int32 bodyIndex)
{
	AMirageCharacter* player = Cast<AMirageCharacter>(otherActor);
	if (player)
	{
		player->canInteract = false;
	}
}


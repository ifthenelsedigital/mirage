// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "UObject/ConstructorHelpers.h"

AEnemyController::AEnemyController(FObjectInitializer const& ObjectInitializer)
{
	static ConstructorHelpers::FObjectFinder<UBehaviorTree> enemyBehaviorTreeObject(TEXT("BehaviorTree'/Game/AI/EnemyBehaviourTree.EnemyBehaviourTree'"));
	if(enemyBehaviorTreeObject.Succeeded())
	{
		enemyBehaviorTree = enemyBehaviorTreeObject.Object;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to find Enemy Behavior Tree"));
	}

	enemyBehaviorTreeComponent = ObjectInitializer.CreateDefaultSubobject<UBehaviorTreeComponent>(this, TEXT("EnemyBehaviorTreeComponent"));
	Blackboard = ObjectInitializer.CreateDefaultSubobject<UBlackboardComponent>(this, TEXT("EnemyBlackboardComponent"));
}

void AEnemyController::BeginPlay()
{
	Super::BeginPlay();

	RunBehaviorTree(enemyBehaviorTree);
//	enemyBehaviorTreeComponent->StartTree(*enemyBehaviorTree);
}

void AEnemyController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if(Blackboard)
	{
		Blackboard->InitializeBlackboard(*enemyBehaviorTree->BlackboardAsset);
	}
}


UBlackboardComponent* AEnemyController::GetEnemyBlackboardComponent() const
{
	return Blackboard;
}

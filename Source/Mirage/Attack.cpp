// Fill out your copyright notice in the Description page of Project Settings.


#include "Attack.h"
#include "EnemyController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "EnemyKeys.h"

UAttack::UAttack(FObjectInitializer const& ObjectInitializer)
{
	NodeName = TEXT("Attack");
}

bool UAttack::isAttackMontageFinished(AEnemy* enemy)
{
	UAnimInstance* animInstance = enemy->GetMesh()->GetAnimInstance();
	if (animInstance)
	{
		return animInstance->Montage_GetIsStopped(enemy->AttackMontage);
	}
	return false;
}

EBTNodeResult::Type UAttack::ExecuteTask(UBehaviorTreeComponent& behaviorTreeComponent, uint8* NodeMemory)
{
    AEnemyController* enemyController = Cast<AEnemyController>(behaviorTreeComponent.GetAIOwner());
    if (!enemyController)
    {
		UE_LOG(LogTemp, Warning, TEXT("Attack task failed: EnemyController not found"));
        return EBTNodeResult::Failed;
    }

    AEnemy* enemy = Cast<AEnemy>(enemyController->GetPawn());
    if (!enemy) return EBTNodeResult::Failed;

    // Only play attack if no montage is currently playing
    if (isAttackMontageFinished(enemy))
    {
		bool canAttack = enemyController->GetEnemyBlackboardComponent()->GetValueAsBool(EnemyKeys::isPlayerInRange);
        if (canAttack)
        {
            enemy->Attack();
        }
    }

    FinishLatentTask(behaviorTreeComponent, EBTNodeResult::Succeeded);
    return EBTNodeResult::Succeeded;
}

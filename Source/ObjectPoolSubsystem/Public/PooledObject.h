// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PooledObject.generated.h"

class UMyObjectPoolSubsystem;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class OBJECTPOOLSUBSYSTEM_API UPooledObject : public UActorComponent
{
	GENERATED_BODY()

public:	
	void Init(UMyObjectPoolSubsystem* Owner);

	//자멸 버튼
	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void RecycleSelf();

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Object Pool")
	bool bIsPoolActive = false;

private:
	UPROPERTY()
	TObjectPtr<UMyObjectPoolSubsystem> ObjectPool;
	
	//자멸버튼
	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;

		
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PooledObjectData.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct FPooledObjectData
{
	GENERATED_BODY()

	FPooledObjectData()
	{
		ActorTemplate = nullptr;
		PoolSize = 1;
		bCanGrow = false;
		ActorName = TEXT("default");

	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object Pool")
	TSubclassOf<AActor> ActorTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object Pool")
	int32 PoolSize;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object Pool")
	bool bCanGrow;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object Pool")
	FString ActorName;


};

USTRUCT(BlueprintType)

struct FSingleObjectPool
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Object Pool")
	TArray<TObjectPtr<class UPooledObject>> PooledObjects;
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "PooledObjectData.h"
#include "MyObjectPoolSubsystem.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPoolerCleanupSignature);


class UPooledObject;

/**
 * 
 */
UCLASS(BlueprintType)
class OBJECTPOOLSUBSYSTEM_API UMyObjectPoolSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	//월드 서브 시스템 시작
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	//월드 서브 시스템 종료
	virtual void Deinitialize() override;

	//블루프린트로 호출한 그 함수
	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void InitializePool(const TArray<FPooledObjectData>& InPooledObjectData);

	//이름으로 액터 찾기
	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	AActor* GetPooledActor(const FString& Name);

	//액터 넘겨주면 회수
	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void RecycleActor(AActor* PooledActor);

	//최종 회수
	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void RecyclePooledObject(UPooledObject* PoolCompRef);

	//집나간 액터 회수
	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void BroadcastPoolerCleanup();

	//전체 회수 델리게이트
	UPROPERTY()
	FPoolerCleanupSignature OnPoolerCleanup;

private:
	

	//서브시스템이 실제로 들고 쓰는 데이터
	UPROPERTY()
	TArray<FPooledObjectData> PooledObjectData;

	//액터에 붙어있는 컴포넌트 모음
	UPROPERTY()
	TArray<FSingleObjectPool> Pools;

	//실제로 풀을 만드는 함수
	void CreatePool();
	
	//컴포넌트가 붙을 액터 만드는 함수
	UPooledObject* CreateOnePoolObject(int32 PoolIndex);

	void RegenItem(int32 PoolIndex, int32 PositionIndex);


};

// Fill out your copyright notice in the Description page of Project Settings.


#include "MyObjectPoolSubsystem.h"
#include "PooledObject.h"

void UMyObjectPoolSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	UE_LOG(LogTemp, Warning, TEXT("ObjectPoolSubsystem begin"));
}

void UMyObjectPoolSubsystem::Deinitialize()
{
	BroadcastPoolerCleanup();

	Pools.Empty();
	PooledObjectData.Empty();

	UE_LOG(LogTemp, Warning, TEXT("ObjectPoolSubsystem End"));
	Super::Deinitialize();
}

void UMyObjectPoolSubsystem::InitializePool(const TArray<FPooledObjectData>& InPooledObjectData)
{
	//내가 입력해둔 데이터 에셋을 받아서 사용
	if (InPooledObjectData.Num() <= 0)
	{
		return;
	}
	PooledObjectData = InPooledObjectData;

	CreatePool();
}

AActor* UMyObjectPoolSubsystem::GetPooledActor(const FString& Name)
{
	int32 CurrentPoolIndex = -1;

	for (int32 i = 0; i < PooledObjectData.Num(); ++i)
	{
		if (PooledObjectData[i].ActorName == Name)
		{
			CurrentPoolIndex = i;
			break;
		}
	}

	if (CurrentPoolIndex == -1)
	{
		return nullptr;
	}
	
	if (!Pools.IsValidIndex(CurrentPoolIndex))
	{
		return nullptr;
	}

	FSingleObjectPool& CurrentPool = Pools[CurrentPoolIndex];

	int32 FirstAvailable = -1;

	for (int32 i = 0; i < CurrentPool.PooledObjects.Num(); ++i)
	{
		UPooledObject* CurrentPooledObject = CurrentPool.PooledObjects[i];

		if (IsValid(CurrentPooledObject))
		{
			if (!CurrentPooledObject->bIsPoolActive)
			{
				FirstAvailable = i;
				break;
			}
		}

		else
		{
			RegenItem(CurrentPoolIndex, i);
			FirstAvailable = i;
			break;
		}
	}

	if (FirstAvailable >= 0)
	{
		UPooledObject* ToReturn = CurrentPool.PooledObjects[FirstAvailable];

		if (!IsValid(ToReturn))
		{
			return nullptr;
		}

		ToReturn->bIsPoolActive = true;
		OnPoolerCleanup.AddUniqueDynamic(ToReturn, &UPooledObject::RecycleSelf);

		AActor* ToReturnActor = ToReturn->GetOwner();

		if (!IsValid(ToReturnActor))
		{
			return nullptr;
		}

		ToReturnActor->SetActorHiddenInGame(false);
		ToReturnActor->SetActorEnableCollision(true);
		ToReturnActor->SetActorTickEnabled(true);

		return ToReturnActor;
	}

	if (!PooledObjectData[CurrentPoolIndex].bCanGrow)
	{
		return nullptr;
	}

	UPooledObject* NewPooledObject = CreateOnePoolObject(CurrentPoolIndex);

	if (!IsValid(NewPooledObject))
	{
		return nullptr;
	}

	CurrentPool.PooledObjects.Add(NewPooledObject);

	NewPooledObject->bIsPoolActive = true;
	OnPoolerCleanup.AddUniqueDynamic(NewPooledObject, &UPooledObject::RecycleSelf);

	AActor* NewActor = NewPooledObject->GetOwner();

	if (!IsValid(NewActor))
	{
		return nullptr;
	}

	NewActor->SetActorHiddenInGame(false);
	NewActor->SetActorEnableCollision(true);
	NewActor->SetActorTickEnabled(true);

	return NewActor;



}

void UMyObjectPoolSubsystem::RecycleActor(AActor* PooledActor)
{
	if (!IsValid(PooledActor))
	{
		return;
	}

	UPooledObject* PoolCompRef = Cast<UPooledObject>(
		PooledActor->GetComponentByClass(UPooledObject::StaticClass())
	);

	if (IsValid(PoolCompRef))
	{
		RecyclePooledObject(PoolCompRef);
	}
}

void UMyObjectPoolSubsystem::RecyclePooledObject(UPooledObject* PoolCompRef)
{
	if (!IsValid(PoolCompRef))
	{
		return;
	}

	OnPoolerCleanup.RemoveDynamic(PoolCompRef, &UPooledObject::RecycleSelf);

	PoolCompRef->bIsPoolActive = false;

	AActor* ReturningActor = PoolCompRef->GetOwner();

	if (!IsValid(ReturningActor))
	{
		return;
	}

	ReturningActor->SetActorHiddenInGame(true);
	ReturningActor->SetActorEnableCollision(false);
	ReturningActor->SetActorTickEnabled(false);
}

void UMyObjectPoolSubsystem::BroadcastPoolerCleanup()
{
	OnPoolerCleanup.Broadcast();
}

void UMyObjectPoolSubsystem::CreatePool()
{
	BroadcastPoolerCleanup();

	Pools.Empty();

	for (int32 PoolIndex = 0; PoolIndex < PooledObjectData.Num(); ++PoolIndex)
	{
		FSingleObjectPool NewPool;

		const int32 PoolSize = PooledObjectData[PoolIndex].PoolSize;

		for (int32 ObjectIndex = 0; ObjectIndex < PoolSize; ++ObjectIndex)
		{
			UPooledObject* NewPooledObject = CreateOnePoolObject(PoolIndex);

			if (IsValid(NewPooledObject))
			{
				NewPool.PooledObjects.Add(NewPooledObject);
			}
		}

		Pools.Add(NewPool);
	}
}

UPooledObject* UMyObjectPoolSubsystem::CreateOnePoolObject(int32 PoolIndex)
{
	if (!GetWorld())
	{
		return nullptr;
	}

	if (!PooledObjectData.IsValidIndex(PoolIndex))
	{
		return nullptr;
	}

	const FPooledObjectData& CurrentData = PooledObjectData[PoolIndex];

	if (!CurrentData.ActorTemplate)
	{
		return nullptr;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Name = FName(*CurrentData.ActorName);
	SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* SpawnedActor = GetWorld()->SpawnActor<AActor>(
		CurrentData.ActorTemplate,
		FVector::ZeroVector,
		FRotator::ZeroRotator,
		SpawnParams
	);

	if (!IsValid(SpawnedActor))
	{
		return nullptr;
	}

	SpawnedActor->SetActorLabel(SpawnedActor->GetName());

	UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);

	if (!IsValid(PoolComp))
	{
		SpawnedActor->Destroy();
		return nullptr;

	}

	PoolComp->RegisterComponent();
	SpawnedActor->AddInstanceComponent(PoolComp);
	PoolComp->Init(this);

	SpawnedActor->SetActorHiddenInGame(true);
	SpawnedActor->SetActorEnableCollision(false);
	SpawnedActor->SetActorTickEnabled(false);

	return PoolComp;
}

void UMyObjectPoolSubsystem::RegenItem(int32 PoolIndex, int32 PositionIndex)
{
	if (!Pools.IsValidIndex(PoolIndex))
	{
		return;
	}

	if (!Pools[PoolIndex].PooledObjects.IsValidIndex(PositionIndex))
	{
		return;
	}

	UPooledObject* NewPooledObject = CreateOnePoolObject(PoolIndex);

	if (!IsValid(NewPooledObject))
	{
		return;
	}

	Pools[PoolIndex].PooledObjects[PositionIndex] = NewPooledObject;
}


// Fill out your copyright notice in the Description page of Project Settings.


#include "PooledObject.h"
#include "MyObjectPoolSubsystem.h"

void UPooledObject::Init(UMyObjectPoolSubsystem* Owner)
{
	bIsPoolActive = false;
	ObjectPool = Owner;
}

void UPooledObject::RecycleSelf()
{
	if (IsValid(ObjectPool))
	{
		ObjectPool->RecyclePooledObject(this);
	}
}

void UPooledObject::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	if (IsValid(ObjectPool))
	{
		ObjectPool->OnPoolerCleanup.RemoveDynamic(this, &UPooledObject::RecycleSelf);
	}

	Super::OnComponentDestroyed(bDestroyingHierarchy);
}

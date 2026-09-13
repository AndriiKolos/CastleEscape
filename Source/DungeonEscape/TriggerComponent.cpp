// Fill out your copyright notice in the Description page of Project Settings.


#include "TriggerComponent.h"

UTriggerComponent::UTriggerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	// Set default box extent
}

void UTriggerComponent::BeginPlay()
{
	Super::BeginPlay();
	if (MoverActor)
	{
		
		Mover = MoverActor->FindComponentByClass<UBaseComponent>();
		if (Mover)
		{
			UE_LOG(LogTemp, Display, TEXT("Successfuly found Mover Component"));
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to find Mover Component"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("MoverActor is null in TriggerComponent"));
	}
	if(IsPressurePlate)
	{
		OnComponentBeginOverlap.AddDynamic(this, &UTriggerComponent::OnOverlapBegin);
		OnComponentEndOverlap.AddDynamic(this, &UTriggerComponent::OnOverlapEnd);
	}
}

void UTriggerComponent::Trigger(bool NewTriggerState)
{
	IsTriggered = NewTriggerState;
	if (Mover)
	{
		Mover->SetShouldMove(NewTriggerState);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("%s Doesnt Have a Mover to Trigger"), *GetOwner()->GetActorNameOrLabel());
	}
}

void UTriggerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UTriggerComponent::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor->ActorHasTag("PressurePlateActivator"))
	{
		ActivatorCount++;
		if (!IsTriggered)
		{
			Trigger(true);
		}
		
	}
}

void UTriggerComponent::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if(OtherActor && OtherActor->ActorHasTag("PressurePlateActivator"))
	{
		ActivatorCount--;
		if (IsTriggered && !ActivatorCount)
		{
			Trigger(false);
		}
	}
}

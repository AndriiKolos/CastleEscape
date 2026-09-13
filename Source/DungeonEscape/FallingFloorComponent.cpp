// Fill out your copyright notice in the Description page of Project Settings.


#include "FallingFloorComponent.h"

// Sets default values for this component's properties
UFallingFloorComponent::UFallingFloorComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UFallingFloorComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	OwnerStartLocation = GetOwner()->GetActorLocation();
	TargetLocation = OwnerStartLocation;
	SetShouldMove(false);
}


// Called every frame
void UFallingFloorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	FVector CurrentLocation = GetOwner()->GetActorLocation();
	ReachedTarget = CurrentLocation.Equals(TargetLocation);
	//UE_LOG(LogTemp, Display, TEXT("ReachedTarget: %s"), ReachedTarget ? TEXT("true") : TEXT("false"));

	if (!ReachedTarget)
	{
		float Speed = MoveOffset.Length() / MoveTime;
		FVector NewLocation = FMath::VInterpConstantTo(CurrentLocation, TargetLocation, DeltaTime, Speed);
		GetOwner()->SetActorLocation(NewLocation);
	}
	// ...
}

void UFallingFloorComponent::SetShouldMove(bool NewShouldMove)
{	
	shouldMove = NewShouldMove;

	if (shouldMove)
	{
		TargetLocation = OwnerStartLocation + MoveOffset;
	}		
	
	
	/*if (NewShouldMove && !shouldMove)
	{
		shouldMove = NewShouldMove;
		OwnerStartLocation = GetOwner()->GetActorLocation();
		TargetLocation = OwnerStartLocation + MoveOffset;
	}*/
}


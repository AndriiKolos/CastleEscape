// Fill out your copyright notice in the Description page of Project Settings.


#include "SpikesComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
USpikesComponent::USpikesComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	
	// ...
}


// Called when the game starts
void USpikesComponent::BeginPlay()
{
	Super::BeginPlay();
	OwnerStartLocation = GetOwner()->GetActorLocation();
	SetShouldMove(false);
	// ...
	
}

void USpikesComponent::Death()
{
	UE_LOG(LogTemp, Warning, TEXT("Spikes reached target location, reloading level"));

	FString CurrentLevelName = GetWorld()->GetName();
	// Reload the current level
	UGameplayStatics::OpenLevel(this, FName(*CurrentLevelName), false);
	//SetShouldMove(false);
}

// Called every frame
void USpikesComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	FVector CurrentLocation = GetOwner()->GetActorLocation();
	ReachedTarget = CurrentLocation.Equals(TargetLocation);

	if (!ReachedTarget)
	{
		float Speed = MoveOffset.Length() / MoveTime;
		FVector NewLocation = FMath::VInterpConstantTo(CurrentLocation, TargetLocation, DeltaTime, Speed);
		GetOwner()->SetActorLocation(NewLocation);
	}
	else if (ReachedTarget && shouldMove)
	{
		Death();
	}

	// ...
}


void USpikesComponent::SetShouldMove(bool NewShouldMove)
{
	shouldMove = NewShouldMove;
	if (shouldMove)
	{
		TargetLocation = OwnerStartLocation + MoveOffset;
	}
	else
	{
		TargetLocation = OwnerStartLocation;
	}
}


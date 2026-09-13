// Fill out your copyright notice in the Description page of Project Settings.


#include "RotatorComponent.h"

// Sets default values for this component's properties
URotatorComponent::URotatorComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void URotatorComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void URotatorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (shouldMove)
	{
		FRotator CurrentRotation = GetOwner()->GetActorRotation();
		GetOwner()->AddActorLocalRotation(RotationVelocity * DeltaTime);
	}

	//UE_LOG(LogTemp, Display, TEXT("From Rotator -> Time since Level began: %f"), GetWorld()->TimeSeconds);
	// ...
}

void URotatorComponent::SetShouldMove(bool NewShouldMove)
{
	shouldMove = NewShouldMove;
}


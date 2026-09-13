// Fill out your copyright notice in the Description page of Project Settings.


#include "CandleComponent.h"

// Sets default values for this component's properties
UCandleComponent::UCandleComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	// ...
}

void UCandleComponent::BeginPlay()
{
	Super::BeginPlay();
	
	SetShouldMove(true);

}

void UCandleComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// ...
}

void UCandleComponent::SetShouldMove(bool NewShouldMove)
{
	NewShouldMove = !NewShouldMove;

	shouldMove = NewShouldMove;
	AActor* Owner = GetOwner();
	UE_LOG(LogTemp, Display, TEXT("From Candle Component -> %s"), *Owner->GetName());
	// later try to make static mesh visible/invisible
	if (Owner)
	{
		UStaticMeshComponent* MeshComp = Cast<UStaticMeshComponent>(
			Owner->GetDefaultSubobjectByName(TEXT("SM_Candle")));
		if (MeshComp)
		{
			//UE_LOG(LogTemp, Display, TEXT("Found Static Mesh Component in %s"), *MeshComp->GetName());
			MeshComp->SetVisibility(!NewShouldMove);
		}
	}
	
	//UE_LOG(LogTemp, Display, TEXT("Candle %s is now %s"), *GetOwner()->GetName(), NewShouldMove ? TEXT("extinguished") : TEXT("lit"));
	

}
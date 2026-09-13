// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BaseComponent.h"

#include "FallingFloorComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DUNGEONESCAPE_API UFallingFloorComponent : public  UBaseComponent//UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UFallingFloorComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	bool GetShouldMove() const;
	virtual void SetShouldMove(bool NewShouldMove) override;

	UPROPERTY(EditAnywhere)
	FVector MoveOffset;
	UPROPERTY(EditAnywhere)
	float MoveTime = 4.0f;


	UPROPERTY(VisibleAnywhere)
	bool ReachedTarget;


	FVector TargetLocation;
	FVector OwnerStartLocation;

		
};

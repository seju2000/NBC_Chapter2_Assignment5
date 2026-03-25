// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"
#include "Engine/Engine.h"

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();
	
	SetActorLocation(FVector(700.f, 700.f, 0.f));

	PrintLocation();

	for (int i = 0; i < 10; i++) {
		float RandomX = FMath::RandRange(-100.f, 100.f);
		float RandomY = FMath::RandRange(-100.f, 100.f);
		
		Move(FVector(RandomX, RandomY, 0.f));

		float RandomYaw = FMath::RandRange(-90.f, 90.f);
		Turn(RandomYaw);

		PrintLocation();
	}
}

void AMyActor::Move(const FVector& Delta)
{
	FVector NewLocation = GetActorLocation() + Delta;
	SetActorLocation(NewLocation);
}

void AMyActor::Turn(float YawDelta)
{
	FRotator NewRotation = GetActorRotation();
	NewRotation.Yaw += YawDelta;
	SetActorRotation(NewRotation);
}

void AMyActor::PrintLocation() const
{
	FVector CurrentLocation = GetActorLocation();

	FString Message = FString::Printf(
		TEXT("Location: X=%.1f, Y=%.1f, Z=%.1f"),
		CurrentLocation.X,
		CurrentLocation.Y,
		CurrentLocation.Z
	);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			5.0f,
			FColor::Green,
			Message
		);
	}
}

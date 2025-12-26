// Fill out your copyright notice in the Description page of Project Settings.


#include "A_Actor.h"
#include "Engine/Engine.h"

// Sets default values
AA_Actor::AA_Actor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

bool RandomEvent(float Prob) {
	int Rand = FMath::RandRange(1, 100);
	if (Rand <= Prob) {
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("Random event activated!")));
		return true;
	}
	else {
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("Random event not activated...")));
		return false;
	}
}

// Called when the game starts or when spawned
void AA_Actor::BeginPlay()
{
	Super::BeginPlay();
	
	FVector ActorLocation = GetActorLocation();
	FRotator ActorRotation = GetActorRotation();
	FVector ActorScale = GetActorScale();
	FVector FormerActorLocation = GetActorLocation();
	FVector DirectionVector;

	double LocMin = -200;
	double LocMax = 200;
	double RotMin = -180;
	double RotMax = 180;
	double ScaMin = 0.3;
	double ScaMax = 2.5;

	int Cnt = 0;
	double TotalDistance = 0;

	if (GEngine) {
		for (int i = 0; i < 10; i++) {
			SetActorLocation(FVector(FMath::RandRange(LocMin, LocMax), FMath::RandRange(LocMin, LocMax), FMath::RandRange(LocMin, LocMax)));
			ActorLocation = GetActorLocation();
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("Current Location : %s"), *ActorLocation.ToString()));
			DirectionVector = FormerActorLocation - ActorLocation;
			TotalDistance += DirectionVector.Size();
			FormerActorLocation = ActorLocation;
			SetActorRotation(FRotator(FMath::RandRange(RotMin, RotMax), FMath::RandRange(RotMin, RotMax), FMath::RandRange(RotMin, RotMax)));
			ActorRotation = GetActorRotation();
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("Current Rotation : %s"), *ActorRotation.ToString()));
			if (RandomEvent(50)) { // 이벤트 발동시 랜덤 스케일 조정 이벤트 발생
				SetActorScale3D(FVector(FMath::RandRange(ScaMin, ScaMax), FMath::RandRange(ScaMin, ScaMax), FMath::RandRange(ScaMin, ScaMax)));
				ActorScale = GetActorScale();
				GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("Current Scale : %s"), *ActorScale.ToString()));
				Cnt++;
			}
		}
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("Total moved distance : %f"), TotalDistance));
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("Total random event activated : %d"), Cnt));
	}

}

// Called every frame
void AA_Actor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


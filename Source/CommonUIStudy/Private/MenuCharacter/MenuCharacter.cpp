// Fill out your copyright notice in the Description page of Project Settings.


#include "MenuCharacter/MenuCharacter.h"

AMenuCharacter::AMenuCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

}

void AMenuCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void AMenuCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMenuCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}


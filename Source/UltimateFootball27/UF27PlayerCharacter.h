#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "UF27PlayerCharacter.generated.h"

UCLASS()
class ULTIMATEFOOTBALL27_API AUF27PlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AUF27PlayerCharacter();

    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    class USpringArmComponent* CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    class UStaticMeshComponent* BodyMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    class UStaticMeshComponent* HeadMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    class UCameraComponent* FollowCamera;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UF27|AI")
    bool bSimpleAI = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UF27|AI")
    bool bGoalkeeper = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UF27|Team")
    int32 TeamId = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UF27|Team")
    FVector HomePosition = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UF27|Ball")
    float KickPower = 1450.0f;

    float LastAIKickTime = -100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UF27|Animation")
    class UAnimMontage* PassMontage = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UF27|Animation")
    class UAnimMontage* ShootMontage = nullptr;

protected:
    virtual void BeginPlay() override;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void TurnCamera(float Value);
    void LookCamera(float Value);
    void KickBall();
    void PassBall();
    void ShootBall();
    void PlayFootballMontage(class UAnimMontage* Montage);
};

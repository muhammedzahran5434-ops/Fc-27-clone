#include "UF27PlayerCharacter.h"
#include "UF27Ball.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "EngineUtils.h"
#include "Animation/AnimMontage.h"\n#include "Animation/AnimInstance.h"

AUF27PlayerCharacter::AUF27PlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 620.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = 600.0f;
    GetCharacterMovement()->BrakingDecelerationWalking = 1800.0f;
    GetCharacterMovement()->GroundFriction = 8.0f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 650.0f;
    CameraBoom->SetRelativeRotation(FRotator(-18.0f, 0.0f, 0.0f));
    CameraBoom->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    // Temporary visual stand-ins. Replace with a rigged footballer Skeletal Mesh in the Content Browser.
    BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BodyMesh"));
    BodyMesh->SetupAttachment(RootComponent);
    BodyMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -5.0f));
    BodyMesh->SetRelativeScale3D(FVector(0.42f, 0.30f, 0.82f));
    BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HeadMesh"));
    HeadMesh->SetupAttachment(RootComponent);
    HeadMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 88.0f));
    HeadMesh->SetRelativeScale3D(FVector(0.24f));
    HeadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeAsset.Succeeded()) BodyMesh->SetStaticMesh(CubeAsset.Object);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (SphereAsset.Succeeded()) HeadMesh->SetStaticMesh(SphereAsset.Object);
}

void AUF27PlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
}

void AUF27PlayerCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!bSimpleAI || !GetWorld()) return;

    AUF27Ball* Ball = nullptr;
    for (TActorIterator<AUF27Ball> It(GetWorld()); It; ++It) { Ball = *It; break; }
    if (!Ball) return;

    const FVector BallLocation = Ball->GetActorLocation();
    if (bGoalkeeper)
    {
        // Goalkeeper stays close to the goal line and tracks the ball laterally.
        const float GoalX = (TeamId == 0) ? -4950.0f : 4950.0f;
        const float TargetY = FMath::Clamp(BallLocation.Y, -320.0f, 320.0f);
        const FVector Target(GoalX, TargetY, GetActorLocation().Z);
        const FVector Delta = Target - GetActorLocation();
        if (Delta.Size2D() > 35.0f) AddMovementInput(Delta.GetSafeNormal2D(), 0.75f);
        return;
    }

    const float DistanceToBall = FVector::Dist2D(GetActorLocation(), BallLocation);
    // Nearest-field-player behaviour is intentionally simple for this first prototype.
    if (DistanceToBall < 2200.0f)
    {
        const FVector ToBall = BallLocation - GetActorLocation();
        if (DistanceToBall > 155.0f) AddMovementInput(ToBall.GetSafeNormal2D(), 0.7f);
        if (DistanceToBall < 240.0f && GetWorld()->GetTimeSeconds() - LastAIKickTime > 1.0f)
        {
            LastAIKickTime = GetWorld()->GetTimeSeconds();
            const FVector AttackDirection = (TeamId == 0) ? FVector(1,0,0) : FVector(-1,0,0);
            Ball->Kick((AttackDirection + FVector(0, FMath::FRandRange(-0.25f,0.25f),0)).GetSafeNormal(), KickPower * 0.7f);
        }
    }
    else
    {
        const FVector ToHome = HomePosition - GetActorLocation();
        if (ToHome.Size2D() > 180.0f) AddMovementInput(ToHome.GetSafeNormal2D(), 0.35f);
    }
}

void AUF27PlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis("MoveForward", this, &AUF27PlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &AUF27PlayerCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &AUF27PlayerCharacter::TurnCamera);
    PlayerInputComponent->BindAxis("LookUp", this, &AUF27PlayerCharacter::LookCamera);
    PlayerInputComponent->BindAction("Kick", IE_Pressed, this, &AUF27PlayerCharacter::KickBall);
    PlayerInputComponent->BindAction("Pass", IE_Pressed, this, &AUF27PlayerCharacter::PassBall);
    PlayerInputComponent->BindAction("Shoot", IE_Pressed, this, &AUF27PlayerCharacter::ShootBall);
}

void AUF27PlayerCharacter::MoveForward(float Value)
{
    if (Controller && Value != 0.0f)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}
void AUF27PlayerCharacter::MoveRight(float Value)
{
    if (Controller && Value != 0.0f)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}
void AUF27PlayerCharacter::TurnCamera(float Value) { AddControllerYawInput(Value); }
void AUF27PlayerCharacter::LookCamera(float Value) { AddControllerPitchInput(Value); }

void AUF27PlayerCharacter::PlayFootballMontage(UAnimMontage* Montage)
{
    if (Montage && GetMesh() && GetMesh()->GetAnimInstance()) PlayAnimMontage(Montage);
}

void AUF27PlayerCharacter::KickBall()
{
    if (!GetWorld()) return;
    for (TActorIterator<AUF27Ball> It(GetWorld()); It; ++It)
    {
        if (FVector::Dist(GetActorLocation(), It->GetActorLocation()) <= 300.0f)
        {
            It->Kick(GetActorForwardVector(), KickPower);
            PlayFootballMontage(ShootMontage);
            break;
        }
    }
}

void AUF27PlayerCharacter::PassBall()
{
    if (!GetWorld()) return;
    for (TActorIterator<AUF27Ball> It(GetWorld()); It; ++It)
    {
        if (FVector::Dist(GetActorLocation(), It->GetActorLocation()) > 320.0f) continue;
        AUF27PlayerCharacter* BestMate = nullptr;
        float BestDistance = TNumericLimits<float>::Max();
        for (TActorIterator<AUF27PlayerCharacter> PlayerIt(GetWorld()); PlayerIt; ++PlayerIt)
        {
            AUF27PlayerCharacter* Candidate = *PlayerIt;
            if (Candidate == this || Candidate->TeamId != TeamId || Candidate->bGoalkeeper) continue;
            const float D = FVector::Dist2D(GetActorLocation(), Candidate->GetActorLocation());
            if (D > 250.0f && D < BestDistance) { BestDistance = D; BestMate = Candidate; }
        }
        FVector Direction = BestMate ? (BestMate->GetActorLocation() - It->GetActorLocation()).GetSafeNormal()
                                     : GetActorForwardVector();
        It->Kick(Direction, KickPower * 0.62f);
        PlayFootballMontage(PassMontage);
        break;
    }
}

void AUF27PlayerCharacter::ShootBall()
{
    if (!GetWorld()) return;
    for (TActorIterator<AUF27Ball> It(GetWorld()); It; ++It)
    {
        if (FVector::Dist(GetActorLocation(), It->GetActorLocation()) <= 360.0f)
        {
            const FVector GoalDirection = (TeamId == 0) ? FVector(1,0,0) : FVector(-1,0,0);
            It->Kick((GoalDirection + FVector(0, FMath::FRandRange(-0.08f,0.08f),0.08f)).GetSafeNormal(), KickPower * 1.35f);
            PlayFootballMontage(ShootMontage);
            break;
        }
    }
}

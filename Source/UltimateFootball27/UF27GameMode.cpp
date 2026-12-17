#include "UF27GameMode.h"
#include "UF27PlayerCharacter.h"
#include "UF27Ball.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/World.h"
#include "Engine/Engine.h"\n#include "Engine/PointLight.h"\n#include "Components/PointLightComponent.h"
#include "Engine/StaticMesh.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

AUF27GameMode::AUF27GameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    DefaultPawnClass = AUF27PlayerCharacter::StaticClass();
    PlayerControllerClass = APlayerController::StaticClass();
}

void AUF27GameMode::BeginPlay()
{
    Super::BeginPlay();
    BuildPitch();
    BuildStadium();

    MatchBall = GetWorld()->SpawnActor<AUF27Ball>(
        AUF27Ball::StaticClass(), FVector(0.0f, 0.0f, 35.0f), FRotator::ZeroRotator);

    SpawnTeams();
    SpawnReferee();
    UpdateScoreboard();
}

void AUF27GameMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bMatchFinished) return;
    UpdateMatchClock(DeltaSeconds);
    CheckGoal();
}

void AUF27GameMode::AddCube(const FVector& Location, const FVector& Scale, const FRotator& Rotation)
{
    AActor* Holder = GetWorld()->SpawnActor<AActor>(Location, Rotation);
    if (!Holder) return;
    UStaticMeshComponent* Mesh = NewObject<UStaticMeshComponent>(Holder);
    UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh) Mesh->SetStaticMesh(CubeMesh);
    Holder->SetRootComponent(Mesh);
    Mesh->SetWorldScale3D(Scale);
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));
    Mesh->RegisterComponent();
    Holder->SetActorLocation(Location);
}

void AUF27GameMode::AddGoal(float XPosition)
{
    const float PostHeight = 240.0f;
    const float HalfWidth = 370.0f;
    AddCube(FVector(XPosition, -HalfWidth, PostHeight * 0.5f), FVector(0.18f, 0.18f, 4.8f));
    AddCube(FVector(XPosition, HalfWidth, PostHeight * 0.5f), FVector(0.18f, 0.18f, 4.8f));
    AddCube(FVector(XPosition, 0.0f, PostHeight), FVector(0.18f, 7.4f, 0.18f));
}

void AUF27GameMode::BuildPitch()
{
    AddCube(FVector(0, 0, -55), FVector(105.0f, 68.0f, 1.0f));
    AddCube(FVector(0, -3400, 2), FVector(105.0f, 0.12f, 0.035f));
    AddCube(FVector(0, 3400, 2), FVector(105.0f, 0.12f, 0.035f));
    AddCube(FVector(-5250, 0, 2), FVector(0.12f, 68.0f, 0.035f));
    AddCube(FVector(5250, 0, 2), FVector(0.12f, 68.0f, 0.035f));
    AddCube(FVector(0, 0, 2), FVector(0.08f, 68.0f, 0.035f));
    AddCube(FVector(0, 0, 3), FVector(0.8f, 0.8f, 0.035f));
    AddCube(FVector(-4300, 0, 2), FVector(0.12f, 20.0f, 0.035f));
    AddCube(FVector(4300, 0, 2), FVector(0.12f, 20.0f, 0.035f));
    AddCube(FVector(-4700, -1000, 2), FVector(11.0f, 0.12f, 0.035f));
    AddCube(FVector(-4700, 1000, 2), FVector(11.0f, 0.12f, 0.035f));
    AddCube(FVector(4700, -1000, 2), FVector(11.0f, 0.12f, 0.035f));
    AddCube(FVector(4700, 1000, 2), FVector(11.0f, 0.12f, 0.035f));
    AddGoal(-5250);
    AddGoal(5250);
}

void AUF27GameMode::BuildStadium()
{
    // Procedural grey stand blocks and light pylons: visual placeholders, not a finished stadium asset.
    for (int32 Side : {-1, 1})
    {
        const float Y = Side * 3950.0f;
        AddCube(FVector(0, Y, 280.0f), FVector(88.0f, 9.0f, 5.0f));
        AddCube(FVector(0, Y, 620.0f), FVector(80.0f, 7.0f, 2.0f));
        for (int32 XSign : {-1, 1})
        {
            AddCube(FVector(XSign * 4700.0f, Y, 900.0f), FVector(1.2f, 1.2f, 18.0f));
            AddCube(FVector(XSign * 4700.0f, Y, 1850.0f), FVector(4.0f, 1.2f, 0.5f));
        }
        // Low-detail crowd stand-ins: replace with crowd meshes/animation for production.
        for (int32 Row = 0; Row < 4; ++Row)
        {
            for (int32 Seat = 0; Seat < 24; ++Seat)
            {
                const float CrowdX = -3300.0f + Seat * 285.0f;
                const float CrowdZ = 430.0f + Row * 135.0f;
                AddCube(FVector(CrowdX, Y - Side * 180.0f, CrowdZ), FVector(0.45f, 0.35f, 0.85f));
            }
        }
    }
    AddCube(FVector(0, 0, -90.0f), FVector(120.0f, 82.0f, 0.5f));

    // Stadium floodlights (basic point lights; tune exposure and lighting in the level later).
    const FVector LightPositions[4] = {
        FVector(-4400,-3900,2100), FVector(4400,-3900,2100),
        FVector(-4400,3900,2100), FVector(4400,3900,2100)
    };
    for (const FVector& LightPos : LightPositions)
    {
        APointLight* Light = GetWorld()->SpawnActor<APointLight>(LightPos, FRotator(-55,0,0));
        if (Light)
        {
            Light->GetLightComponent()->SetIntensity(180000.0f);
            Light->GetLightComponent()->SetAttenuationRadius(9500.0f);
        }
    }
}

void AUF27GameMode::SpawnTeams()
{
    // The possessed pawn is the user's player: Team 0 attacks toward +X.
    AUF27PlayerCharacter* UserPlayer = Cast<AUF27PlayerCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
    if (UserPlayer)
    {
        UserPlayer->TeamId = 0;
        UserPlayer->HomePosition = FVector(-1800, 0, 100);
        UserPlayer->SetActorLocation(UserPlayer->HomePosition);
    }

    const FVector Team0[10] = {
        FVector(-3500,-2200,100), FVector(-3500,-1100,100), FVector(-3500,1100,100), FVector(-3500,2200,100),
        FVector(-1700,-2600,100), FVector(-1700,-900,100), FVector(-1700,900,100), FVector(-1700,2600,100),
        FVector(500,-1100,100), FVector(500,1100,100)
    };
    for (int32 i=0; i<9; ++i)
    {
        AUF27PlayerCharacter* P = GetWorld()->SpawnActor<AUF27PlayerCharacter>(
            AUF27PlayerCharacter::StaticClass(), Team0[i], FRotator(0,0,0));
        if (P) { P->TeamId=0; P->bSimpleAI=true; P->HomePosition=Team0[i]; P->GetCharacterMovement()->MaxWalkSpeed=500.0f; }
    }

    // Away team: 10 outfield players plus one goalkeeper.
    for (int32 i=0; i<10; ++i)
    {
        const float X = (i < 4) ? 3500.0f : 1700.0f;
        const float Y = (i % 4 - 1.5f) * 1250.0f;
        const FVector Pos(X, Y, 100);
        AUF27PlayerCharacter* P = GetWorld()->SpawnActor<AUF27PlayerCharacter>(
            AUF27PlayerCharacter::StaticClass(), Pos, FRotator(0,180,0));
        if (P) { P->TeamId=1; P->bSimpleAI=true; P->HomePosition=Pos; P->GetCharacterMovement()->MaxWalkSpeed=490.0f; }
    }
    const FVector KeeperPos(4920,0,100);
    AUF27PlayerCharacter* Keeper = GetWorld()->SpawnActor<AUF27PlayerCharacter>(
        AUF27PlayerCharacter::StaticClass(), KeeperPos, FRotator(0,180,0));
    if (Keeper) { Keeper->TeamId=1; Keeper->bSimpleAI=true; Keeper->bGoalkeeper=true; Keeper->HomePosition=KeeperPos; Keeper->GetCharacterMovement()->MaxWalkSpeed=520.0f; }

    // Home goalkeeper.
    const FVector HomeKeeperPos(-4920,0,100);
    AUF27PlayerCharacter* HomeKeeper = GetWorld()->SpawnActor<AUF27PlayerCharacter>(
        AUF27PlayerCharacter::StaticClass(), HomeKeeperPos, FRotator::ZeroRotator);
    if (HomeKeeper) { HomeKeeper->TeamId=0; HomeKeeper->bSimpleAI=true; HomeKeeper->bGoalkeeper=true; HomeKeeper->HomePosition=HomeKeeperPos; }
}

void AUF27GameMode::SpawnReferee()
{
    AUF27PlayerCharacter* Referee = GetWorld()->SpawnActor<AUF27PlayerCharacter>(
        AUF27PlayerCharacter::StaticClass(), FVector(0, 650, 100), FRotator::ZeroRotator);
    if (Referee)
    {
        Referee->TeamId = 2;
        Referee->bSimpleAI = false;
        Referee->GetCharacterMovement()->MaxWalkSpeed = 520.0f;
    }
}

void AUF27GameMode::UpdateMatchClock(float DeltaSeconds)
{
    ElapsedSeconds += DeltaSeconds;
    HudUpdateAccumulator += DeltaSeconds;
    if (HudUpdateAccumulator >= 1.0f)
    {
        HudUpdateAccumulator = 0.0f;
        UpdateScoreboard();
    }
    if (ElapsedSeconds >= MatchLengthSeconds)
    {
        bMatchFinished = true;
        if (GEngine) GEngine->AddOnScreenDebugMessage(10, 8.0f, FColor::Yellow, TEXT("FULL TIME"));
    }
}

void AUF27GameMode::CheckGoal()
{
    if (!MatchBall) return;
    const FVector BallPos = MatchBall->GetActorLocation();
    if (FMath::Abs(BallPos.Y) > 390.0f || BallPos.Z > 260.0f) return;

    if (BallPos.X > 5300.0f) { ++HomeScore; ResetAfterGoal(); }
    else if (BallPos.X < -5300.0f) { ++AwayScore; ResetAfterGoal(); }
}

void AUF27GameMode::ResetAfterGoal()
{
    if (MatchBall) MatchBall->ResetBall(FVector(0,0,40));
    UpdateScoreboard();
}

void AUF27GameMode::UpdateScoreboard()
{
    if (!GEngine) return;
    const int32 TotalSeconds = FMath::Max(0, FMath::FloorToInt(ElapsedSeconds));
    const int32 Minutes = TotalSeconds / 60;
    const int32 Seconds = TotalSeconds % 60;
    const FString Board = FString::Printf(TEXT("UF27  |  HOME %d - %d AWAY  |  %02d:%02d"),
        HomeScore, AwayScore, Minutes, Seconds);
    GEngine->AddOnScreenDebugMessage(10, 1.2f, FColor::White, Board);
}

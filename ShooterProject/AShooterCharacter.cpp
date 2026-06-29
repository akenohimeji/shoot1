#include "AShooterCharacter.h" // ЭТОТ ИНКЛУД ДОЛЖЕН БЫТЬ ПЕРВЫМ!
#include "InputCoreTypes.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "AWeaponBase.h"
#include "InputMappingContext.h"



AAShooterCharacter::AAShooterCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AAShooterCharacter::BeginPlay()
{
    Super::BeginPlay();

    // Подключаем Input Mapping Context, чтобы кнопки начали работать
    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            if (DefaultMappingContext)
            {
                Subsystem->AddMappingContext(DefaultMappingContext, 0);
            }
        }
    }

    // Создаем оружие при старте игры
    SpawnDefaultWeapon();
}

void AAShooterCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    // ПРИНУДИТЕЛЬНАЯ СВЯЗЬ КЛАВИШ НАПРЯМУЮ ИЗ C++ (В обход багов движка)
    if (DefaultMappingContext)
    {
        // Очищаем прошлые бинды, если они забаговались
        DefaultMappingContext->UnmapAll();

        // Привязываем Левую Кнопку Мыши к действию стрельбы
        DefaultMappingContext->MapKey(FireAction, EKeys::LeftMouseButton);

        // Привязываем клавишу R к действию перезарядки
        DefaultMappingContext->MapKey(ReloadAction, EKeys::R);
    }

    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        // Связываем экшены с нашими C++ функциями
        EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &AAShooterCharacter::StartFire);
        EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed, this, &AAShooterCharacter::StopFire);
        EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &AAShooterCharacter::ManualReload);
    }
}


void AAShooterCharacter::StartFire()
{
    if (CurrentWeapon)
    {
        CurrentWeapon->StartFire();
    }
}

void AAShooterCharacter::StopFire()
{
    if (CurrentWeapon)
    {
        CurrentWeapon->StopFire();
    }
}

void AAShooterCharacter::ManualReload()
{
    if (CurrentWeapon)
    {
        CurrentWeapon->Reload();
    }
}

void AAShooterCharacter::SpawnDefaultWeapon()
{
    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = this;

    // Спауним базовый класс оружия
    CurrentWeapon = GetWorld()->SpawnActor<AWeaponBase>(AWeaponBase::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);

    if (CurrentWeapon)
    {
        // Подписываемся на делегат пустого магазина
        CurrentWeapon->OnClipEmpty.AddDynamic(this, &AAShooterCharacter::OnWeaponClipEmpty);
    }
}

void AAShooterCharacter::OnWeaponClipEmpty()
{
    if (CurrentWeapon)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Auto-Reload Triggered!"));

        // Автоматически прекращаем огонь и перезаряжаемся
        CurrentWeapon->StopFire();
        CurrentWeapon->Reload();
    }
}

void AAShooterCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

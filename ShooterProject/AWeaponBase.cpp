#include "AWeaponBase.h"

AWeaponBase::AWeaponBase()
{
    PrimaryActorTick.bCanEverTick = false;

    // Инициализируем патроны при старте
    CurrentAmmo = MaxCurrentAmmo;
    TotalAmmo = MaxTotalAmmo;
}

void AWeaponBase::BeginPlay()
{
    Super::BeginPlay();
}

void AWeaponBase::StartFire()
{
    // Сразу делаем первый выстрел и запускаем циклический таймер
    Fire();
    GetWorldTimerManager().SetTimer(FireTimerHandle, this, &AWeaponBase::Fire, FireRate, true);
}

void AWeaponBase::StopFire()
{
    // Останавливаем таймер при отпускании кнопки стрельбы
    GetWorldTimerManager().ClearTimer(FireTimerHandle);
}

void AWeaponBase::Fire()
{
    if (CurrentAmmo > 0)
    {
        // Выводим отладочное сообщение о выстреле
        GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::Yellow, TEXT("Pew!"));

        DecrementBullets();
    }
    else
    {
        // Если патроны кончились во время удержания кнопки — стопаем таймер
        StopFire();
    }
}

void AWeaponBase::DecrementBullets()
{
    CurrentAmmo--;
    GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Green, FString::Printf(TEXT("Ammo: %d / %d"), CurrentAmmo, TotalAmmo));

    if (CurrentAmmo <= 0)
    {
        // Вызываем бродкаст делегата, сигнализируя, что обойма пуста
        OnClipEmpty.Broadcast();
    }
}

bool AWeaponBase::IsClipFull() const
{
    return CurrentAmmo == MaxCurrentAmmo;
}

bool AWeaponBase::CanReload() const
{
    // Расширенное условие: нельзя перезаряжаться с полной обоймой или если нет патронов в запасе
    return !IsClipFull() && TotalAmmo > 0;
}

void AWeaponBase::Reload()
{
    if (!CanReload()) return;

    ChangeClip();
}

void AWeaponBase::ChangeClip()
{
    // Логика автоматической/ручной смены магазина
    int32 AmmoNeeded = MaxCurrentAmmo - CurrentAmmo;
    int32 AmmoToTake = FMath::Min(AmmoNeeded, TotalAmmo);

    CurrentAmmo += AmmoToTake;
    TotalAmmo -= AmmoToTake;

    GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Blue, TEXT("Weapon Reloaded!"));
}

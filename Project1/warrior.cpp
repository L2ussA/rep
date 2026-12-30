#include "Warrior.h"

#include <iostream>
#include <utility>

using namespace std;

Warrior::Warrior()
{
    className = "Воин";
    damage = 20;
    health = 30;
    armor = 15;
}

Warrior::Warrior(string name, unsigned int targetLvl) : Warrior()
{
    this->name = move(name);

    while (lvl < static_cast<short>(targetLvl))
        LvlUp();
}

void Warrior::Create()
{
    cout << "Вы создали воина!\n";
    cout << "Задайте имя игрока: ";
    cin >> name;

    if (weapons.empty())
    {
        cout << "Выберите оружие:\n";

        // Меню строится перебором enum: новое оружие появится здесь само
        for (short i = static_cast<short>(WeaponType::Fists);
             i < static_cast<short>(WeaponType::Count); ++i)
        {
            const WeaponType type = static_cast<WeaponType>(i);
            cout << i << " - " << GetWeaponName(type) << " (урон +" << CreateWeapon(type).damage << ")\n";
        }

        short choice = 0;
        cout << ">> ";
        cin >> choice;

        if (choice < static_cast<short>(WeaponType::Fists) || choice >= static_cast<short>(WeaponType::Count))
        {
            cout << "Такого оружия нет, берём кулаки.\n";
            choice = static_cast<short>(WeaponType::Fists);
        }

        weapons.push_back(CreateWeapon(static_cast<WeaponType>(choice)));
    }

    GetInfo();
    GetWeapon();
}

void Warrior::GetInfo() const
{
    NPC::GetInfo();
    cout << "Сила: " << strength << '\n';
}

void Warrior::GetWeapon() const
{
    if (weapons.empty())
    {
        cout << "Оружие отсутствует.\n";
        return;
    }

    cout << name << " взял в руки оружие: " << weapons[0].name << '\n';
    cout << "Добавка к урону: " << weapons[0].damage << '\n';
}

void Warrior::Relaculate()
{
    NPC::Relaculate();
    damage += static_cast<unsigned int>(strength / 10);
    health += static_cast<unsigned int>(strength / 5);
}

Warrior::~Warrior()
{
    cout << name << " пал смертью храбрых\n";
}

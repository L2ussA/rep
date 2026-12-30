#include "NPC.h"

#include <iostream>
#include <iomanip>
#include <windows.h>

using namespace std;

NPC::NPC()
{
    name = "npc";
    damage = 2;
    health = 5;
    lvl = 1;
    armor = 2;
}

unsigned int NPC::GetDamage() const
{
    return damage;
}

unsigned int NPC::GetHealth() const
{
    return health;
}

void NPC::SetHealth(unsigned int health)
{
    this->health = health;
}

void NPC::GetInfo() const
{
    cout << "Имя: " << name << '\n';
    cout << "Класс: " << className << '\n';
    cout << "Здоровье: " << health << '\n';
    cout << "Урон: " << damage << '\n';
    cout << "Уровень: " << lvl << '\n';
    cout << "Броня: " << armor << '\n';
}

void NPC::Save(ostream& file) const
{
    file << quoted(name) << '\n' << damage << ' ' << health << ' '
        << armor << ' ' << lvl << ' ' << '\n';
}

bool NPC::Load(istream& file)
{
    int weaponChoice = 0;
    long long savedDamage, savedHealth, savedArmor, savedLvl;
    if (!(file >> quoted(name) >> savedDamage >> savedHealth >> savedArmor >> savedLvl >> weaponChoice))
        return false;

    if (name.empty() || savedDamage < 0 || savedDamage > 1000000 ||
        savedHealth < 0 || savedHealth > 1000000 || savedArmor < 0 || savedArmor > 1000000 ||
        savedLvl < 1 || savedLvl > 32767 || weaponChoice < 1 || weaponChoice > 5)
        return false;

    damage = static_cast<unsigned int>(savedDamage);
    health = static_cast<unsigned int>(savedHealth);
    armor = static_cast<unsigned int>(savedArmor);
    lvl = static_cast<short>(savedLvl);
    PrepareCharacter();
    return true;
}

void NPC::LvlUp()
{
    cout << name << " получил новый уровень\n";
    ++lvl;
    Relaculate();
}

void NPC::Relaculate()
{
    damage += static_cast<unsigned int>(1 + lvl * 0.1);
    health += static_cast<unsigned int>(1 + lvl * 0.1);
    armor += static_cast<unsigned int>(1 + lvl * 0.1);
}

void TakeDamage(NPC* npc, unsigned int damage)
{
    if (npc == nullptr)
        return;

    if (damage >= npc->health)
        npc->health = 0;
    else
        npc->health -= damage;

    cout << "Получено урона: " << damage << '\n';
    cout << "Текущее здоровье: " << npc->health << " HP\n";
}

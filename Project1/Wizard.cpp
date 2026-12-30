#include "Wizard.h"

#include <iostream>

using namespace std;

Wizard::Wizard()
{
    className = "Волшебник";
    damage = 27;
    health = 21;
    armor = 10;
}

void Wizard::Create()
{
    cout << "Вы создали волшебника!\n";
    cout << "Задайте имя игрока: ";
    cin >> name;

    if (spells.empty())
    {
        Spell spell;
        spell.damage = 2;
        spell.name = "Вспышка";
        spells.push_back(spell);
    }

    GetInfo();
    LearnSpell();
}

void Wizard::GetInfo() const
{
    NPC::GetInfo();
    cout << "Интеллект: " << intellect << '\n';
}

void Wizard::LearnSpell() const
{
    if (spells.empty())
    {
        cout << "Заклинания отсутствуют.\n";
        return;
    }

    cout << name << " изучил заклинание: " << spells[0].name << '\n';
    cout << "Добавка к урону: " << spells[0].damage << '\n';
}

void Wizard::Relaculate()
{
    NPC::Relaculate();
    damage += static_cast<unsigned int>(intellect / 10);
}

Wizard::~Wizard()
{
    cout << name << " испускает дух\n";
}

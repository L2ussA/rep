#pragma once

#include <string>

class NPC
{
protected:
    std::string name{ "npc" };
    std::string className{ "NPC" };

    unsigned int damage{ 2 };
    unsigned int health{ 5 };
    short lvl{ 1 };
    unsigned int armor{ 2 };
    virtual void PrepareCharacter() = 0;

private:
    bool isEnemy{ true };

public:
    NPC();

    unsigned int GetDamage() const;
    unsigned int GetHealth() const;
    void SetHealth(unsigned int health);

    // Каждый игровой класс сам реализует своё создание.
    virtual void Create() = 0;
    void Save(std::ostream& file) const;
    bool Load(std::istream& file);
    virtual void GetInfo() const;

    void LvlUp();
    virtual void Relaculate();

    virtual ~NPC() = default;

    friend void TakeDamage(NPC* npc, unsigned int damage);
};

void TakeDamage(NPC* npc, unsigned int damage);

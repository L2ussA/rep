#pragma once

#include "NPC.h"

#include <memory>

class Player
{
private:
    std::unique_ptr<NPC> currentCharacter{ nullptr };
    CharacterType currentClass{ CharacterType::Warrior };

public:
    bool Create(CharacterType characterType);
    NPC* GetCharacter();
    bool Save(const std::string& filename) const;
    bool Load(const std::string& filename);
};

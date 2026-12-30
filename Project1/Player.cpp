#include "Player.h"

#include "CharacterFactory.h"

#include <utility>
#include <iostream>
#include <fstream>

using namespace std;

bool Player::Create(CharacterType characterType)
{
    auto character = CharacterFactory::CreateCharacter(characterType);

    if (character == nullptr)
        return false;

    character->Create();
    if (std::cin.eof())
        return false;
    currentCharacter = move(character);
    currentClass = characterType;

    return true;
}

NPC* Player::GetCharacter()
{
    return currentCharacter.get();

}

bool Player::Save(const string& filename) const
{
    if (currentCharacter == nullptr)
        return false;

    ofstream file(filename);
    if (!file)
        return false;

    file << "HEROGAME_SAVE_V1\n" << static_cast<int>(currentClass) << '\n';
    currentCharacter->Save(file);
    file.close();
    return static_cast<bool>(file);
}

bool Player::Load(const string& filename)
{
    ifstream file(filename);
    string version;
    int choise = 0;
    if (!(file >> version >> choise) || version != "HEROGAME_SAVE_V1" || choise < 1 || choise > 3)
        return false;

    CharacterType characterType = static_cast<CharacterType>(choise);
    auto character = CharacterFactory::CreateCharacter(characterType);
    if (character == nullptr || !character->Load(file))
        return false;

    currentCharacter = move(character);
    currentClass = characterType;
    return true;
}

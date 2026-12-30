#include <iostream>
#include <limits>
#include <windows.h>

#include "CharacterFactory.h"
#include "GameState.h"
#include "Player.h"

using namespace std;

// Читает число из консоли. Если введено не число (например, буква),
// сбрасывает ошибку cin, очищает ввод и возвращает 0 (такого пункта нет).
short ReadChoice()
{
    short value = 0;
    cout << ">> ";

    if (!(cin >> value))
    {
        cin.clear();
        // Скобки вокруг max нужны из-за макроса max в windows.h
        cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        return 0;
    }

    return value;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    Player player;
    GameState state = GameState::CharacterCreation;

    while (state != GameState::Exit)
    {
        switch (state)
        {
        case GameState::CharacterCreation:
        {
            cout << "Кем ты хочешь играть?\n";

            for (short i = static_cast<short>(CharacterType::Warrior);
                i < static_cast<short>(CharacterType::Count); ++i)
            {
                cout << i << " - " << CharacterFactory::GetName(static_cast<CharacterType>(i)) << '\n';
            }

            const short choice = ReadChoice();
            CharacterType characterType = static_cast<CharacterType>(choice);

            if (player.Create(characterType))
            {
                state = GameState::MainMenu; // герой создан, идём в меню
            }
            else
            {
                cout << "Такого героя нет! Попробуй ещё раз.\n\n";
                // state не меняем: этот же этап повторится
            }
            break;
        }

        case GameState::MainMenu:
        {
            cout << "\n=== Главное меню ===\n";
            cout << "1 - Сюжет\n";
            cout << "2 - Характеристики\n";
            cout << "3 - Выход\n";

            switch (ReadChoice())
            {
            case 1:
                state = GameState::Story;
                break;
            case 2:
                state = GameState::CharacterInfo;
                break;
            case 3:
                state = GameState::Exit;
                break;
            case 4:
                cout << (player.Save("save.txt") ? "Игра сохранена!\n" : "Ошибка сохранения!\n");
                break;

            case 5:
                cout << (player.Load("save.txt") ? "Игра загружена!\n" : "Ошибка загрузки!\n");
                break;
            default:
                cout << "Неверный пункт меню, попробуй ещё раз.\n";
                break; // остаёмся в MainMenu
            }
            break;
        }

        case GameState::Story:
        {
            cout << "\nВ город пришла весть: пропал торговый караван.\n";
            cout << "Ищут того, кто отправится на поиски...\n";
            state = GameState::MainMenu; // возвращаемся в меню
            break;
        }

        case GameState::CharacterInfo:
        {
            // Проверка на nullptr, чтобы не обратиться к несуществующему герою
            if (player.GetCharacter())
            {
                cout << '\n';
                player.GetCharacter()->GetInfo();
            }
            else
            {
                cout << "Герой ещё не создан.\n";
            }
            state = GameState::MainMenu;
            break;
        }

        case GameState::Exit:
            break; // сюда не попадём: цикл while уже завершился бы
        }
    }

    cout << "\nДо встречи!\n";
    return 0;
}
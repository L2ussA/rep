#pragma once

// Этапы игры. Переменная этого типа хранит, что выполняется прямо сейчас.
enum class GameState
{
    CharacterCreation, // выбор и создание героя
    MainMenu,          // главное меню
    Story,             // текстовое событие
    CharacterInfo,     // характеристики героя
    Exit               // завершение игры
};

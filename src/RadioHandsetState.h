#pragma once

enum class RadioHandsetState
{
    Down,
    Up,
    PttPressed,
    PttReleased
};

inline const char* radioHandsetStateToString(RadioHandsetState state)
{
    switch (state)
    {
    case RadioHandsetState::Down: return "Down";
    case RadioHandsetState::Up: return "Up";
    case RadioHandsetState::PttPressed: return "PttPressed";
    case RadioHandsetState::PttReleased: return "PttReleased";
    }

    return "unknown";
}

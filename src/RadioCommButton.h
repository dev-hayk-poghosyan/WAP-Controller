#pragma once

#include "neokon-shared/PlusEnum.h"

#include <QString>

/**
 * Indices of the controlling buttons of the radio communication.
 */
enum class RadioCommButton
{
    callLine1 = 0,
    callLine2 = 1,
    emergencyCall = 2,
    ptt1 = 3,
    ptt2 = 4,
    handsetSensor1 = 5,
    handsetSensor2 = 6,
    test = 7,

    /**
     * GSM-R Line related buttons.
     */
    number1 = 8,
    number2 = 9,
    number3 = 10,
    number4 = 11,
    number5 = 12,
    number6 = 13,
    number7 = 14,
    number8 = 15,
    number9 = 16,
    number0 = 17,
    ok = 18,
    cancel = 19,
    reg = 20,
    sg = 21,
    brightnessDown = 22,
    brightnessUp = 23,
    st = 24,
    mu = 25,
    down = 26,
    up = 27,
    book = 28,
    sig = 29,
    askAlarm = 30,
    askAlarmPTT = 31,
    emergencyCall1 = 32,

    callOtherDriver = 33,
    callOperationControl = 34,
    callEco = 35,
    callSignaller = 36,

    aidCall = 37,
    paCall = 38,
    cab2cabCall = 39,
    signalBellCall = 40,

    directCall = 41,

    crewCall = 42,

    emergencyCall80x = 43,
    allPa80x = 44,
    paFirstClass80x = 45,
    paStandardClass80x = 46,
    callEnd80x = 47,
    ic80x = 48,
    ic80xLess = 49,
    ic80xMore = 50,

    cab2CabClass170 = 51,
    egressClass170 = 52,
    class170Selector = 53,

    count
};

enum class RadioStationVariant
{
    Class390,
    Class80x,
    Class80xLumo,
    Class80xHull,
    Class170,
};

RadioStationVariant fromString(const QString& str);

/**
 * Index of the state of GSMR Emergency Group Call lamp in the package of communication
 * between the radio client and the gsmr controller.
 */
static const int gsmrEmergencyByteIdx = 80;

/**
 * Index of the state of GSMR Urgent Call lamp in the package of communication
 * between the radio client and the gsmr controller.
 */
static const int gsmrUrgentByteIdx = 81;

/**
 * Converts @p button to string.
 */
std::string toString(RadioCommButton button);

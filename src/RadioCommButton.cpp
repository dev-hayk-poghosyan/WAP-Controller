#include "RadioCommButton.h"

RadioStationVariant fromString(const QString& str)
{
    if (str.compare(QStringLiteral("Class80x"), Qt::CaseInsensitive) == 0)
    {
        return RadioStationVariant::Class80x;
    }
    if (str.compare(QStringLiteral("Class80xLum"), Qt::CaseInsensitive) == 0)
    {
        return RadioStationVariant::Class80xLumo;
    }
    if (str.compare(QStringLiteral("Class80xHul"), Qt::CaseInsensitive) == 0)
    {
        return RadioStationVariant::Class80xHull;
    }
    if (str.compare(QStringLiteral("Class170"), Qt::CaseInsensitive) == 0)
    {
        return RadioStationVariant::Class170;
    }

    return RadioStationVariant::Class390;
}

std::string toString(RadioCommButton button)
{
    // TO-DO: Use magic_enum instead of this.

    switch (button)
    {
    case RadioCommButton::callLine1:
         return "callLine1";
    case RadioCommButton::callLine2:
         return "callLine2";
    case RadioCommButton::emergencyCall:
         return "emergencyCall";
    case RadioCommButton::ptt1:
         return "ptt1";
    case RadioCommButton::ptt2:
         return "ptt2";
    case RadioCommButton::handsetSensor1:
         return "handsetSensor1";
    case RadioCommButton::handsetSensor2:
         return "handsetSensor2";
    case RadioCommButton::test:
         return "test";
    case RadioCommButton::number1:
         return "number1";
    case RadioCommButton::number2:
         return "number2";
    case RadioCommButton::number3:
         return "number3";
    case RadioCommButton::number4:
         return "number4";
    case RadioCommButton::number5:
         return "number5";
    case RadioCommButton::number6:
         return "number6";
    case RadioCommButton::number7:
         return "number7";
    case RadioCommButton::number8:
         return "number8";
    case RadioCommButton::number9:
         return "number9";
    case RadioCommButton::number0:
         return "number0";
    case RadioCommButton::ok:
         return "ok";
    case RadioCommButton::cancel:
         return "cancel";
    case RadioCommButton::reg:
         return "reg";
    case RadioCommButton::sg:
         return "sg";
    case RadioCommButton::brightnessDown:
         return "brightnessDown";
    case RadioCommButton::brightnessUp:
         return "brightnessUp";
    case RadioCommButton::st:
         return "st";
    case RadioCommButton::mu:
         return "mu";
    case RadioCommButton::down:
         return "down";
    case RadioCommButton::up:
         return "up";
    case RadioCommButton::book:
         return "book";
    case RadioCommButton::sig:
         return "sig";
    case RadioCommButton::askAlarm:
         return "askAlarm";
    case RadioCommButton::askAlarmPTT:
         return "askAlarmPTT";
    case RadioCommButton::emergencyCall1:
         return "emergencyCall1";
    case RadioCommButton::callOtherDriver:
         return "callOtherDriver";
    case RadioCommButton::callOperationControl:
         return "callOperationControl";
    case RadioCommButton::callEco:
         return "callEco";
    case RadioCommButton::callSignaller:
         return "callSignaller";
    case RadioCommButton::aidCall:
         return "aidCall";
    case RadioCommButton::paCall:
         return "paCall";
    case RadioCommButton::cab2cabCall:
         return "cab2cabCall";
    case RadioCommButton::signalBellCall:
         return "signalBellCall";
    case RadioCommButton::directCall:
         return "directCall";
    case RadioCommButton::crewCall:
         return "crewCall";
    case RadioCommButton::emergencyCall80x:
         return "emergencyCall80x";
    case RadioCommButton::allPa80x:
         return "allPa80x";
    case RadioCommButton::paFirstClass80x:
         return "paFirstClass80x";
    case RadioCommButton::paStandardClass80x:
         return "paStandardClass80x";
    case RadioCommButton::callEnd80x:
         return "callEnd80x";
    case RadioCommButton::ic80x:
         return "ic80x";
    case RadioCommButton::ic80xLess:
         return "ic80xLess";
    case RadioCommButton::ic80xMore:
         return "ic80xMore";
    case RadioCommButton::cab2CabClass170:
         return "cab2CabClass170";
    case RadioCommButton::egressClass170:
         return "egressClass170";
    case RadioCommButton::class170Selector:
         return "class170Selector";
    case RadioCommButton::count:
         return "count";
    }

    return std::string("Unknown");
}

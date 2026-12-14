#pragma once

#include <QString>

/**
 * Static class to wrap save unhandled errors Exception Trap
 * (debug minidump on crash)
 */
class UnhandledExceptionsTool
{
public:
    static void setup(const QString& reportOutputDirName);
    static void addFileToSavelist(const QString& filename);
};

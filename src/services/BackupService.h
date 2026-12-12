#pragma once

class BackupService
{
public:
    static int backup();
    static bool hasValidBackup();
    static void restore();
};
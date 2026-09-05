#include <windows.h>
#include <tlhelp32.h>
#include <unordered_set>
#include <fstream>
#include <string>
#include <thread>
#include <atomic>
#include <filesystem>

SERVICE_STATUS serviceStatus;
SERVICE_STATUS_HANDLE serviceStatusHandle;
std::atomic<bool> running = true;

std::unordered_set<std::wstring> blocked;
FILETIME lastWriteTime{};

const wchar_t* LIST_PATH = L"C:\\Program Files\\AppBlocker\\blocked.txt";

FILETIME GetFileTimeStamp()
{
    WIN32_FILE_ATTRIBUTE_DATA data{};
    GetFileAttributesExW(LIST_PATH, GetFileExInfoStandard, &data);
    return data.ftLastWriteTime;
}

void LoadBlockedList()
{
    blocked.clear();
    std::wifstream file(LIST_PATH);
    std::wstring line;

    while (std::getline(file, line))
        if (!line.empty())
            blocked.insert(line);

    lastWriteTime = GetFileTimeStamp();
}

void KillBlockedProcesses()
{
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32W pe{ sizeof(pe) };

    if (Process32FirstW(snap, &pe))
    {
        do {
            if (blocked.contains(pe.szExeFile))
            {
                HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, pe.th32ProcessID);
                if (h)
                {
                    TerminateProcess(h, 1);
                    CloseHandle(h);
                }
            }
        } while (Process32NextW(snap, &pe));
    }

    CloseHandle(snap);
}

void MonitorLoop()
{
    LoadBlockedList();

    while (running)
    {
        // Recarrega se o arquivo mudar
        FILETIME current = GetFileTimeStamp();
        if (CompareFileTime(&current, &lastWriteTime) != 0)
            LoadBlockedList();

        KillBlockedProcesses();
        Sleep(300);
    }
}

void WINAPI ServiceCtrlHandler(DWORD ctrl)
{
    if (ctrl == SERVICE_CONTROL_STOP)
    {
        running = false;
        serviceStatus.dwCurrentState = SERVICE_STOPPED;
        SetServiceStatus(serviceStatusHandle, &serviceStatus);
    }
}

void WINAPI ServiceMain(DWORD, LPWSTR*)
{
    serviceStatusHandle = RegisterServiceCtrlHandlerW(L"AppBlocker", ServiceCtrlHandler);

    serviceStatus.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    serviceStatus.dwCurrentState = SERVICE_RUNNING;
    serviceStatus.dwControlsAccepted = SERVICE_ACCEPT_STOP;
    SetServiceStatus(serviceStatusHandle, &serviceStatus);

    MonitorLoop();
}

int wmain()
{
    SERVICE_TABLE_ENTRYW table[] =
    {
        { (LPWSTR)L"AppBlocker", ServiceMain },
        { nullptr, nullptr }
    };

    StartServiceCtrlDispatcherW(table);
    return 0;
}

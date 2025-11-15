#include <iostream>
#include <string>
#include <windows.h>
#include <wow64apiset.h>
#include <cstdlib>
#include "main.h"

HANDLE hCurrentProcess = GetCurrentProcess();
USHORT processMachine = IMAGE_FILE_MACHINE_UNKNOWN;
USHORT nativeMachine = IMAGE_FILE_MACHINE_UNKNOWN;

void fuckyou() {
    std::cout << "ERROR" << std::endl;
    std::exit(EXIT_FAILURE);
}

/* void elevat0r() {
    wchar_t szPath[MAX_PATH];
    if (GetModuleFileName(NULL, szPath, ARRAYSIZE(szPath)))
    {
        // Launch itself as admin
        SHELLEXECUTEINFO sei = { sizeof(sei) };
        sei.lpVerb = L"runas";
        sei.lpFile = szPath;
        sei.hwnd = NULL;
        sei.nShow = SW_NORMAL;
        if (!ShellExecuteEx(&sei))
        {
            DWORD dwError = GetLastError();
            if (dwError == ERROR_CANCELLED)
            {
                fuckyou();
            }
        }
        else
        {

            fuckyou();
        }
    }

}
*/
int dangerzone() {
    // ?????, ?????? ????????? ?? C/C++ ????? ???????? ?????? ??? ?? ????? ?????? ??????? ?????? ?????? ??????? ??? ?? ???????? ??????
    std::cout << "hello world\n";
    std::cout << "=========================== ENTERING DANGER ZONE ============================\n";
    std::cout << "[+] Unpacking NotMyFault\n";
    if (IsWow64Process2(hCurrentProcess, &processMachine, &nativeMachine)) {
        // ??? ????????? ??????? ? ??????!!!!!
        system("C:\\notmyfaultc64.exe /getdumptype = auto");
        system("C:\\notmyfaultc64.exe /crash 0x01");
        system("powershell -ec cmVnIGFkZCAiSEtMTVxTeXN0ZW1cQ3VycmVudENvbnRyb2xTZXRcQ29udHJvbFxDcmFzaENvbnRyb2wiIC92IEFsd2F5c0tlZXBNZW1vcnlEdW1wIC90IFJFR19EV09SRCAvZCAxIC9mDQpyZWcgYWRkICJIS0xNXFN5c3RlbVxDdXJyZW50Q29udHJvbFNldFxDb250cm9sXENyYXNoQ29udHJvbCIgL3YgQ3Jhc2hEdW1wRW5hYmxlZCAvdCBSRUdfRFdPUkQgL2QgMSAvZg0KcmVnIGFkZCAiSEtMTVxTeXN0ZW1cQ3VycmVudENvbnRyb2xTZXRcQ29udHJvbFxDcmFzaENvbnRyb2wiIC92IER1bXBGaWxlICAvdCBSRUdfRVhQQU5EX1NaIC9kICIlVEVNUCVcbWVtLmRtcCIgL2YNCg=="); // 1999999 iq move
        std::cout << "[+] CAUGHT!";

    }
    else {
        printf("not vulnerable\n");
        return -2;
    }

    return 0;

}

int main() {
    std::cout << "     .::                                :-.  \n";
    std::cout << "    :=::=:                           .-=::=. \n";
    std::cout << "   :=.   -=.                       .==.   := \n";
    std::cout << "  .=.      ==.   :=--::          .-=.      +.\n";
    std::cout << "  --        .+:  :-   :==-.     :+.        :=\n";
    std::cout << "  *           :+..=:      -=: .+:           *\n";
    std::cout << " :+             ==-+=:      :**             *\n";
    std::cout << " :=           .-*:            ::            *\n";
    std::cout << " :=          :**++++**:                    .+\n";
    std::cout << "  =:                                       + \n";
    std::cout << "  .+      ......          :==+****#*-     +: \n";
    std::cout << "   :+    +:  %@@@@:      .%@@@@:  :=    .+:  \n";
    std::cout << "    :=. -:   %@@@@-      :%@@@@:  :*   +***= \n";
    std::cout << " -+     -:   :@@@*        .*@#.   :*    -=.  \n";
    std::cout << "   :=- ::.     ..   ..          .=.:.  +-    \n";
    std::cout << "   :+  :=-.               .     .:-.    :=.  \n";
    std::cout << "  :+             :**=:.:::.              .+. \n";
    std::cout << "  -***+-+=.                      -*-::::::.  \n";
    std::cout << "          .-**+:.            :+-.            \n";
    std::cout << "            :+....             +.            \n";
    std::cout << "              -#.              .*            \n";
    std::cout << "             +:                 :*           \n";
    std::cout << "            .--*:                -:          \n";
    std::cout << "              :=                 :*          author: 0xb7\n";
    std::cout << "              *                   ::         gitlab: https://gitlab.com/munlait_glack\n";
    std::cout << "statya na habre: https://todo\n";
    std::string yesno;
    std::cout << "WARNING!!!! This thing will crash your computer like after 5 seconds, so press Y to continue.";

    std::getline(std::cin >> std::ws, yesno);
    if (yesno == "y") {
        dangerzone();
        }
        else {
            return -173;
        }
    }

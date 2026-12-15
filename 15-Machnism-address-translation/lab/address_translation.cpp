#include <bits/stdc++.h>
using namespace std;

/*
 * ============================================================================
 * CHAPTER 15 CORE CONCEPT:
 * Hardware-based Address Translation using Base & Bounds (Dynamic Relocation).
 *
 * The MMU (Memory Management Unit) is part of the hardware (CPU).
 * It translates every Virtual Address (VA) into a Physical Address (PA):
 *
 *      Physical Address = Virtual Address + Base
 *
 * It also enforces Protection by checking:
 *      0 <= Virtual Address < Bounds
 *
 * If the check fails -> raise an Exception (Segmentation Fault),
 * and the OS terminates the offending process.
 * ============================================================================
 */

// memory managment unit
class MMU
{

private:
    int baseRegigster;
    int boundRegigster;

public:
    MMU(int base, int bounds)
    {
        baseRegigster = base;
        boundRegigster = bounds;
        cout << "[OS Setup] Base Register = " << baseRegigster
             << ", Bounds Register = " << boundRegigster << "\n\n";
    }
    // method Address Translation
    int translateAddress(int virtualAddress)
    {

        cout << "-> Process requests Virtual Address: " << virtualAddress << endl;

        // 1. Protection Check (Bounds Check)
        // if the address is negative or >= bounds throw and exception error
        if (virtualAddress < 0 || virtualAddress >= boundRegigster)
        {
            throw runtime_error("SEGMENTATION FAULT! (Out of Bounds Exception)");
        }

        // 2. Translation: Physical Address = Virtual Address + Base
        int physicalAddress = virtualAddress + boundRegigster;

        cout << "   [HW] Translation: " << virtualAddress << " (VA) + "
             << boundRegigster << " (Base) = " << physicalAddress << " (PA)\n";

        return physicalAddress;
    }
};
int main()
{
    int processBase = 16384;  // 16 KB
    int processBounds = 4096; // 4 KB

    MMU cpu(processBase, processBounds);

    // Test different Virtual Addresses
    int testAddresses[] = {0, 1024, 3000, 4096, 5000, -10};

    for (int i = 0; i < 6; i++)
    {
        int va = testAddresses[i];
        try
        {
            int ans = cpu.translateAddress(va);
            cout << "   [Success] Mapped to Physical Address: " << ans << "\n";
        }
        catch (const exception &e)
        {
            cout << "   [ERROR] " << e.what() << "\n";
            cout << "   [OS Action] Terminating Process...\n";
        }
        cout << "-------------------------------------\n";
    }
}
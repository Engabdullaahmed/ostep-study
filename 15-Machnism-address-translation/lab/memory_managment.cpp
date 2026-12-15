#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

const int SLOT_SIZE = 4 * 1024; // 4 KB per slot
const int NUM_SLOTS = 4;        // 4 slots => 16 KB physical memory

struct PCB
{
    int pid;
    string name;
    int slot;
    int base;
    int bounds;
};

class OS
{
private:
    vector<bool> usedSlot; // false = free (Free List) at memory

public:
    OS() : usedSlot(NUM_SLOTS, false) {}

    // create process allocate free slot
    PCB createProcess(int pid, string name, int usedSize)
    {
        for (int i = 0; i < NUM_SLOTS; i++)
        {
            if (!usedSlot[i])
            {
                usedSlot[i] = true; // change the state
                PCB p{pid, name, i, i * SLOT_SIZE, SLOT_SIZE};
                cout << "[OS] Created " << name << " -> Slot " << i
                     << " (Base=" << p.base << ", Bounds=" << p.bounds << ")\n";
                cout << "     Process uses only " << usedSize
                     << " bytes; " << (SLOT_SIZE - usedSize)
                     << " bytes wasted inside slot (Internal Fragmentation)\n";
                return p;
            }
        }
        throw runtime_error("No free memory slot available!");
    }

    // end the process
    void terminateProcess(const PCB &p)
    {
        usedSlot[p.slot] = false;
        cout << "[OS] Terminated " << p.name << " -> Slot " << p.slot
             << " returned to Free List\n";
    }

    // Context switch: save old process state to new one
    void contextSwitch(const PCB &oldP, const PCB &newP)
    {
        cout << "[OS] Save    " << oldP.name
             << " (Base=" << oldP.base << ", Bounds=" << oldP.bounds << ") to PCB\n";
        cout << "[OS] Restore " << newP.name
             << " (Base=" << newP.base << ", Bounds=" << newP.bounds << ")\n";
    }
};

// Hardware translation for a specific process
int translate(const PCB &p, int virtualAddress)
{
    if (virtualAddress < 0 || virtualAddress >= p.bounds)
        throw runtime_error("SEGMENTATION FAULT (out of bounds)");
    return p.base + virtualAddress; // Physical = Virtual + Base
}

int main()
{

    OS os;

    PCB p1 = os.createProcess(1, "Process A", 1000);
    PCB p2 = os.createProcess(2, "Process B", 1000);

    cout << "\n--- Translation while Process A is running ---\n";
    cout << "VA 100 in Process A -> PA " << translate(p1, 100) << "\n";

    cout << "\n--- Context Switch: A -> B ---\n";
    os.contextSwitch(p1, p2);
    cout << "VA 100 in Process B -> PA " << translate(p2, 100) << "\n";
    cout << "Same Virtual Address, different Physical Address (isolation!)\n";

    cout << "\n--- Terminate Process A ---\n";
    os.terminateProcess(p1);

    cout << "\n--- Create Process C (reuses freed slot) ---\n";
    PCB p3 = os.createProcess(3, "Process C", 2000);

    cout << "\n--- Protection test on Process B ---\n";
    try
    {
        translate(p2, 5000); 
    }
    catch (const exception &e)
    {
        cout << "[HW EXCEPTION] " << e.what() << "\n";
        cout << "[OS HANDLER] Terminating Process B\n";
    }

    return 0;
}
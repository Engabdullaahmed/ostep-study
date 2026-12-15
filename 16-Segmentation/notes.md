# Chapter 16: Segmentation

## 🎯 1. The Core Concept (The Crux)
In Chapter 15, placing an entire address space contiguously in physical memory with a single `base` and `bounds` pair wasted memory in the empty gap between the **stack** and the **heap** (especially in sparse address spaces like a 32-bit address space where only megabytes are used)[cite: 1].

- **The Problem:** How do we support a large address space with (potentially) lots of free space between the stack and the heap without wasting physical memory or limiting flexibility?[cite: 1]
- **The Solution:** **Segmentation** — instead of one `base` and `bounds` pair for the whole address space, provide a `base` and `bounds` (or `size`) pair per **logical segment** (such as **Code**, **Heap**, and **Stack**) so each segment can be placed independently in physical memory[cite: 1, 2, 3].

---

## 🧩 2. Address Space & Physical Placement
A canonical virtual address space has three main logical segments (e.g., 16 KB total: `0KB`–`16KB`)[cite: 2]:

- **Program Code:** Placed starting at `0KB` (e.g., `0KB`–`2KB`)
- **Heap:** Placed after code (e.g., `4KB`–`6KB`) and grows downward toward higher addresses
- **Stack:** Placed at the bottom of the virtual address space (e.g., `14KB`–`16KB`) and grows upward toward lower addresses[cite: 2]

Because each segment has its own `base` and `size`/`bounds`, the OS only allocates physical memory for the segments actually used—supporting **sparse address spaces** and placing each segment in different regions of physical memory (e.g., inside a 64 KB physical memory with 16 KB reserved for the OS)[cite: 2, 3].

---

## ⚙️ 3. Address Translation & Bounds Checking
To translate a virtual address into a physical address, the hardware extracts the **segment** and the **offset** within that segment[cite: 4, 5]:

- **Offset Calculation:** The offset is the distance (in bytes) from the start of the segment—not the raw virtual address if the segment starts above 0 (for example, if heap starts at `4KB` = `4096` and virtual address is `4200`, `offset = 4200 - 4096 = 104`, then `phys_addr = base + 104`)
- **Bounds Check:** Before accessing memory, hardware checks that the offset is within `bounds` (`size`); if out of bounds, it raises an exception/trap to the OS (leading to a **segmentation fault** / **segmentation violation**)[cite: 3, 4, 5]

---

## 🔍 4. Identifying Which Segment: Explicit vs. Implicit
How does the MMU know which segment a virtual address belongs to?[cite: 4, 5]

- **Explicit Approach:** Uses top bits of the virtual address to select the segment and the remaining lower bits as the offset[cite: 4, 5].
  - Example (14-bit virtual address, top 2 bits for segment, bottom 12 bits for offset):
    - `Segment = (VirtualAddress & SEG_MASK) >> SEG_SHIFT` (with `SEG_MASK = 0x3000`, `SEG_SHIFT = 12`)
    - `Offset = VirtualAddress & OFFSET_MASK` (with `OFFSET_MASK = 0xFFF`)
    - Check `if (Offset >= Bounds[Segment])` -> raise protection/bounds fault; else `PhysAddr = Base[Segment] + Offset`[cite: 4, 5]
- **Implicit Approach:** Hardware infers the segment from how the address was formed (e.g., instruction fetch from `PC` -> **Code**; based on stack/base pointer -> **Stack**; otherwise -> **Heap**)[cite: 5].

---

## 📉 5. Handling the Stack (Negative Growth)
Unlike code and heap (which grow positively), the **stack** often grows **backwards** (in the negative direction)[cite: 5, 6]:

- Hardware tracks a **direction bit** (e.g., `Grows Positive?`: `1` for positive growth, `0` for negative growth)
- **Example from Chapter:** With a 14-bit address space and a 4 KB max segment size, virtual address `15 KB` (`0x3C00`) has top bits `11` (stack) and initial offset `3 KB`. Subtracting the 4 KB max segment size gives a negative offset of `3KB - 4KB = -1KB`. Adding this to the stack `base` (`28KB`) yields physical address `27KB`, with bounds checked against `|-1KB| < size`[cite: 5, 6]

---

## 🛡️ 6. Sharing & Protection Bits
Segmentation makes sharing memory across processes practical while preserving isolation[cite: 6]:

- Each segment entry can include **protection bits** specifying permissions such as **Read**, **Write**, and **Execute**
- **Code Sharing:** Multiple processes can map their virtual code segments to the same physical code segment marked **Read-Execute**, saving memory while preventing processes from modifying shared code
- If a process attempts a disallowed operation (such as writing to a read-only segment or executing a non-executable one), the hardware raises an exception for the OS to handle[cite: 6, 7]

---

## 🧱 7. Coarse-Grained vs. Fine-Grained Segmentation
- **Coarse-Grained:** A small number of relatively large segments per address space (e.g., Code, Stack, Heap)[cite: 7].
- **Fine-Grained:** Many smaller segments (often with compiler support and an in-memory **segment table**), allowing finer control and more flexible memory usage at the cost of extra hardware/table complexity[cite: 7].

---

## 🧠 8. Operating System Responsibilities
- **Context Switch:** Save current segment register values (into the process's PCB/state) and restore the incoming process's segment registers[cite: 7].
- **Managing Free Physical Memory:** Because segments have **variable sizes**, the OS must track free holes in physical memory and place each segment where it fits[cite: 7, 8].

---

## 🚨 9. Limitations: External Fragmentation & Sparse Flexibility
- **External Fragmentation:** Over time, allocating and freeing variable-sized segments leaves scattered small free holes in physical memory. Even if total free memory is enough (e.g., `24 KB` free across non-contiguous gaps), a single request (e.g., `20 KB`) can fail if no single contiguous hole is large enough[cite: 8].
  - **Compaction:** The OS pauses processes, copies segments into one contiguous block, updates segment registers, and merges free space into one large chunk—effective, but costly in memory bandwidth and CPU time[cite: 8].
  - **Free-List Allocation Algorithms:** Approaches like **best-fit**, **worst-fit**, **first-fit**, or **buddy algorithm** try to reduce fragmentation, though none eliminate it completely[cite: 8].
- **Limited Flexibility for Sparse Segments:** If a single logical segment (like a large heap) is sparsely used, keeping it as one segment still limits granularity compared to finer mechanisms[cite: 9].

---

## 🚀 10. Summary & Next Steps
- **Segmentation** improves on single `base/bounds` by supporting **sparse address spaces**, **fast hardware translation**, **code sharing**, and **protection**, while avoiding unused stack–heap gap allocation[cite: 1, 5, 6, 9].
- Its main drawback is **external fragmentation** caused by **variable-sized** allocations—motivating **Paging** in upcoming chapters, which avoids variable-sized chunks altogether[cite: 8, 9].
![alt text](images/image_.png)
![alt text](images/image.png)

 Seed 1
Base = 13884, Limit (Bounds) = 290

VA 0 (782): ❌ Out of Bounds

VA 1 (261): ✅ Valid ➔ PA = 13884 + 261 = 14145

VA 2 (507): ❌ Out of Bounds

VA 3 (460): ❌ Out of Bounds

VA 4 (667): ❌ Out of Bounds

🔹 Seed 2 
Base = 15529, Limit (Bounds) = 500

VA 0 (57): ✅ Valid ➔ PA = 15529 + 57 = 15586

VA 1 (86): ✅ Valid ➔ PA = 15529 + 86 = 15615

VA 2 (855): ❌ Out of Bounds

VA 3 (753): ❌ Out of Bounds

VA 4 (685): ❌ Out of Bounds

🔹 Seed 3 
Base = 8916, Limit (Bounds) = 316

VA 0 (378): ❌ Out of Bounds

VA 1 (618): ❌ Out of Bounds

VA 2 (640): ❌ Out of Bounds

VA 3 (67): ✅ Valid ➔ PA = 8916 + 67 = 8983

VA 4 (13): ✅ Valid ➔ PA = 8916 + 13 = 8929


![alt text](images/image-2.png)
![alt text](images/image-1.png)

Setting the bounds register (-l) to 1024 (the default 1 KB address space size) ensures that all randomly generated virtual addresses (0–1023) remain within bounds.
With Base = 13835 and Limit = 1024, all 10 generated virtual addresses (maximum 929) are VALID and translated using Physical Address = Virtual Address + Base.

![alt text](images/image-3.png)



![alt text](images/image---.png)
![alt text](images/image-2-.png)
Running with larger parameters (-a 4096, -p 65536) preserves the same translation and bounds-checking rules: Physical = Virtual + Base and VA < Bounds.
To keep all generated addresses valid, the bounds register must be at least the address space size (4096), and to fit the whole space in physical memory, Max Bounds = 65536 - Base.

![alt text](images/image--1-.png)

# Task 9 – Memory Hierarchy and I/O (4 marks)

## Typical hierarchy (approximate modern values)

| Level          | Access time     | Typical size     |
|----------------|-----------------|------------------|
| Registers      | < 1 ns          | bytes–KB         |
| L1 cache       | ~1 ns           | 32–64 KB         |
| L2 cache       | ~4 ns           | 256 KB–1 MB      |
| L3 cache       | ~20 ns          | 8–32 MB          |
| Main memory    | ~100 ns         | 8–256 GB         |
| SSD            | ~100 µs         | hundreds of GB   |
| HDD            | ~10 ms          | TBs              |
| Network / tape | 10 ms–seconds   | unlimited        |

## Where to keep each data type

- **Live monitor readings / alarms**: registers + L1/L2 (must be serviced in < 10 ms).  
- **Recent patient records needed by a nurse**: main memory / SSD cache.  
- **Full MRI volumes**: main memory while being reconstructed; then SSD / archival store.  
- **Long-term patient database**: SSD + HDD / object store with replication.

## Programmed I/O vs interrupts vs DMA

- **Programmed I/O (polling)**: CPU constantly checks device status. Simple but wastes CPU and power.  
- **Interrupt-driven**: device signals CPU when ready. CPU free for other work; still one interrupt per small transfer.  
- **DMA**: device writes directly into memory; one interrupt (or none) at end of large block. Essential for MRI (hundreds of MB).

## Effect of caching

Caches hide the latency of main memory and storage. For sequential image data, large prefetching and DMA into cache-friendly buffers dramatically improve throughput.

## Alternative – one interrupt per word for a 500 MB image

500 MB = 500 × 2²⁰ bytes ≈ 524 288 000 bytes.  
If each word is 4 bytes → ≈ 131 072 000 interrupts.  

Each interrupt costs thousands of cycles (save state, run handler, restore). Total CPU time would be enormous and the system would be unusable. DMA (or at least large block interrupts) is mandatory.

## Big-O note

Transferring *n* bytes with DMA is O(1) interrupts (plus the bus transfer itself).  
One interrupt per word is Θ(*n*) interrupts – unacceptable for large medical images.

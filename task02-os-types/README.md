# Task 2 – OS Types Comparison (3 marks)

## Which system type fits each environment

| Environment              | Best-fit system type          | Justification |
|--------------------------|-------------------------------|---------------|
| Bedside monitors         | Hard real-time                | Deterministic ≤ 10 ms response; no paging or unbounded interrupts. |
| Nurses’ tablets          | Handheld / mobile             | Battery, touch UI, app sandbox, intermittent connectivity. |
| Doctors’ workstations    | Desktop / personal            | Interactive GUI, moderate concurrency, local files. |
| Patient database         | Clustered + distributed       | Fail-over, shared storage, continuous availability. |
| MRI imaging server       | Multiprocessor (SMP)          | Parallel image reconstruction across many cores. |
| Three-hospital network   | Distributed                   | Independent sites with controlled sharing of records. |

## SMP vs asymmetric multiprocessing for imaging

- **SMP**: all processors run the same OS image and share memory. Ideal for MRI – threads scheduled on any core, shared address space for large image buffers.
- **Asymmetric**: one master runs the OS; others are slaves. More complex, less flexible. SMP is preferred.

## Cluster fail-over for the database

A two-node active-passive or active-active Linux cluster with shared storage (or synchronous replication) provides automatic fail-over in seconds. A single large multiprocessor has a single point of failure (motherboard, power domain, kernel panic).

## Alternative – one large multiprocessor instead of a cluster

| Criterion     | Large multiprocessor | Cluster |
|---------------|----------------------|---------|
| Availability  | Single failure domain | Fail-over between nodes |
| Cost          | High (big iron)      | Commodity servers + interconnect |
| Throughput    | Excellent inside one box | Scales by adding nodes |
| Memory        | Large shared memory  | Per-node memory + shared storage |

Cluster wins on availability and cost for a hospital database that must never stop.

# Task 1 – Requirements Evaluation (4 marks)

## Device-by-device requirements

| Device                    | Response time          | Reliability               | Throughput                 | Battery / Power        | Security                     |
|---------------------------|------------------------|---------------------------|----------------------------|------------------------|------------------------------|
| Bedside monitors          | Hard real-time ≤ 10 ms | Extremely high            | Moderate (continuous)      | AC + UPS               | High (alarm integrity)       |
| Nurses’ tablets           | Soft real-time (s)     | High                      | Low–moderate               | Critical (shift-long)  | High (patient data)          |
| Doctors’ workstations     | Interactive            | High                      | Moderate                   | AC                     | High (access control)        |
| Patient database server   | Soft real-time         | Near 100 % uptime         | High (concurrent queries)  | AC + redundant PSU     | Critical (records)           |
| MRI imaging server        | Soft / batch           | High                      | Very high (large images)   | AC                     | High (PHI)                   |
| Inter-hospital link       | Soft                   | High                      | Moderate–high              | N/A                    | Critical (encryption)        |

## Conflicts

- Response time vs battery on tablets.
- Reliability vs live administration on the database.
- Throughput vs latency on the MRI server.
- One general-purpose OS cannot satisfy 10 ms hard deadlines, multi-day battery life and 24×7 database availability at the same time.

## Critical to patient safety

1. Monitor alarm latency (≤ 10 ms).
2. Database continuous availability and integrity.
3. Confidentiality and integrity of patient records on every device.

## Lessons from classic OS types

- **Batch** – overnight MRI processing and large reports; never monitors.
- **Time-sharing** – workstations and tablets.
- **Personal / desktop** – doctors’ stations.
- **Mobile** – tablets (power, sandbox, touch).
- **Hard real-time** – monitors (fixed priority, bounded latency).

## Ranking of requirements **per environment**

### Bedside monitors
1. Response time (≤ 10 ms)  
2. Reliability  
3. Security / integrity of alarms  
4. Throughput  
5. Power (AC + UPS assumed)

### Nurses’ tablets
1. Battery life  
2. Security of patient data  
3. Soft response time  
4. Reliability  
5. Throughput

### Doctors’ workstations
1. Security / access control  
2. Interactive response  
3. Reliability  
4. Throughput  
5. Power (AC)

### Patient database server
1. Reliability / continuous availability  
2. Security of records  
3. Throughput  
4. Soft response time  
5. Power (redundant)

### MRI imaging server
1. Throughput  
2. Reliability  
3. Security  
4. Soft response time  
5. Power

### Inter-hospital link
1. Security (encryption, mutual auth)  
2. Reliability  
3. Throughput  
4. Soft response time

## Alternative – one general-purpose OS everywhere

A single general-purpose kernel cannot guarantee 10 ms worst-case latency, cannot optimise for multi-day battery life, and cannot provide the isolation and fail-over required by the database without heavy extra layers. Specialised OS families are required.

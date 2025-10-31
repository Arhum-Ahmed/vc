import os
import re
import csv

# === CONFIG ===
BASE_DIR = "bots-out"   # <-- change this
OUTPUT_FILE = "vc_bots_LRU_8.csv"

# === REGEX PATTERNS ===
l1_pattern = re.compile(r"system\.ruby\.l1_cntrl(\d+)\.backInvIn\.m_msg_count\s+(\d+)")
l2_pattern = re.compile(r"system\.ruby\.l2_cntrl0\.backInvOut\.m_msg_count\s+(\d+)")
miss_pattern = re.compile(r"system\.ruby\.l1_cntrl0\.profiler\.m_num_l1_miss\s+(\d+)")
hit_pattern = re.compile(r"system\.ruby\.l1_cntrl0\.profiler\.m_num_l1_hit\s+(\d+)")
vc_hit_pattern = re.compile(r"system\.ruby\.l1_cntrl0\.profiler\.m_num_victim_hit\s+(\d+)")
sim_time_pattern = re.compile(r"simSeconds\s+([\d.]+)")

# === COLLECT DATA ===
rows = []

for folder in sorted(os.listdir(BASE_DIR)):
    folder_path = os.path.join(BASE_DIR, folder)
    if not os.path.isdir(folder_path):
        continue

    stats_path = os.path.join(folder_path, "stats.txt")
    if not os.path.exists(stats_path):
        print(f"[WARN] No stats.txt found in {folder}")
        continue

    with open(stats_path, "r") as f:
        content = f.read()

    # Extract values
    l1_matches = l1_pattern.findall(content)
    l2_match = l2_pattern.search(content)
    miss_match = miss_pattern.search(content)
    hit_match  = hit_pattern.search(content)
    vc_hit_match  = vc_hit_pattern.search(content)
    sim_match = sim_time_pattern.search(content)

    # Convert to structured data
    folder_data = {
        "Folder": folder,
        "Execution_Time": sim_match.group(1) if sim_match else "N/A",
        "L2_backInvOut": l2_match.group(1) if l2_match else "N/A",
        "L1_hit": hit_match.group(1) if hit_match else "N/A",
        "VC_hit": vc_hit_match.group(1) if vc_hit_match else "N/A",
        "L1_miss": miss_match.group(1) if miss_match else "N/A"
    }

    # Add L1 entries dynamically (0–7 or fewer)
    for ctrl, count in l1_matches:
        folder_data[f"L1_cntrl{ctrl}_backInvIn"] = count

    rows.append(folder_data)

# === DETERMINE ALL KEYS (FOR CSV HEADERS) ===
all_keys = set()
for row in rows:
    all_keys.update(row.keys())
headers = ["Folder"] + sorted(k for k in all_keys if k != "Folder")

# === WRITE TO CSV ===
with open(OUTPUT_FILE, "w", newline="") as csvfile:
    writer = csv.DictWriter(csvfile, fieldnames=headers)
    writer.writeheader()
    for row in rows:
        writer.writerow(row)

print(f"[DONE] Data extracted to {OUTPUT_FILE}")


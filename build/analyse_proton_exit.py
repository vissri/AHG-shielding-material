import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from pathlib import Path

# =========================
# User settings
# =========================
input_file = "proton_exit_angles.csv"   # change if needed
output_dir = Path("analysis_output")
output_dir.mkdir(exist_ok=True)

# =========================
# Read file safely
# =========================
try:
    df = pd.read_csv(input_file)
except:
    df = pd.read_csv(input_file, sep=r"\s+|\t+|,", engine="python")

# Clean column names
df.columns = [c.strip() for c in df.columns]

required_cols = [
    "eventID",
    "category",
    "kinetic_energy_MeV",
    "theta_deg",
    "phi_deg",
    "exit_z_mm"
]

for col in required_cols:
    if col not in df.columns:
        raise ValueError(f"Missing required column: {col}")

# Convert numeric columns
numeric_cols = ["eventID", "kinetic_energy_MeV", "theta_deg", "phi_deg", "exit_z_mm"]
for col in numeric_cols:
    df[col] = pd.to_numeric(df[col], errors="coerce")

df = df.dropna(subset=numeric_cols + ["category"]).copy()

# =========================
# Split by category
# =========================
trans = df[df["category"].str.lower() == "transmitted"].copy()
back = df[df["category"].str.lower() == "backscattered"].copy()

# =========================
# Summary statistics
# =========================
total = len(df)
n_trans = len(trans)
n_back = len(back)

summary_lines = []
summary_lines.append(f"Total escaped protons recorded = {total}")
summary_lines.append(f"Transmitted = {n_trans}")
summary_lines.append(f"Backscattered = {n_back}")

if total > 0:
    summary_lines.append(f"Transmitted fraction among recorded exits = {n_trans/total:.6f}")
    summary_lines.append(f"Backscattered fraction among recorded exits = {n_back/total:.6f}")

def add_stats(name, subset):
    summary_lines.append("")
    summary_lines.append(f"--- {name} ---")
    if len(subset) == 0:
        summary_lines.append("No events")
        return
    summary_lines.append(f"Count = {len(subset)}")
    summary_lines.append(f"Kinetic energy: mean = {subset['kinetic_energy_MeV'].mean():.6f} MeV")
    summary_lines.append(f"Kinetic energy: std  = {subset['kinetic_energy_MeV'].std(ddof=1):.6f} MeV")
    summary_lines.append(f"Kinetic energy: min  = {subset['kinetic_energy_MeV'].min():.6f} MeV")
    summary_lines.append(f"Kinetic energy: max  = {subset['kinetic_energy_MeV'].max():.6f} MeV")
    summary_lines.append(f"Theta: mean = {subset['theta_deg'].mean():.6f} deg")
    summary_lines.append(f"Theta: std  = {subset['theta_deg'].std(ddof=1):.6f} deg")
    summary_lines.append(f"Theta: min  = {subset['theta_deg'].min():.6f} deg")
    summary_lines.append(f"Theta: max  = {subset['theta_deg'].max():.6f} deg")
    summary_lines.append(f"Phi: mean = {subset['phi_deg'].mean():.6f} deg")
    summary_lines.append(f"Phi: std  = {subset['phi_deg'].std(ddof=1):.6f} deg")
    summary_lines.append(f"Phi: min  = {subset['phi_deg'].min():.6f} deg")
    summary_lines.append(f"Phi: max  = {subset['phi_deg'].max():.6f} deg")

add_stats("Transmitted", trans)
add_stats("Backscattered", back)

summary_text = "\n".join(summary_lines)
print(summary_text)

with open(output_dir / "summary.txt", "w") as f:
    f.write(summary_text)

# =========================
# Save separated files
# =========================
trans.to_csv(output_dir / "transmitted_only.csv", index=False)
back.to_csv(output_dir / "backscattered_only.csv", index=False)

# =========================
# Helper for plots
# =========================
def save_hist(data, column, title, xlabel, filename, bins=50):
    if len(data) == 0:
        return
    plt.figure(figsize=(7,5))
    plt.hist(data[column], bins=bins, edgecolor="black")
    plt.xlabel(xlabel)
    plt.ylabel("Counts")
    plt.title(title)
    plt.tight_layout()
    plt.savefig(output_dir / filename, dpi=300)
    plt.close()

# =========================
# Histograms
# =========================
save_hist(df, "kinetic_energy_MeV", "All Escaped Protons: Kinetic Energy", "Kinetic Energy (MeV)", "all_energy_hist.png")
save_hist(df, "theta_deg", "All Escaped Protons: Theta", "Theta (deg)", "all_theta_hist.png")
save_hist(df, "phi_deg", "All Escaped Protons: Phi", "Phi (deg)", "all_phi_hist.png")

save_hist(trans, "kinetic_energy_MeV", "Transmitted Protons: Kinetic Energy", "Kinetic Energy (MeV)", "transmitted_energy_hist.png")
save_hist(trans, "theta_deg", "Transmitted Protons: Theta", "Theta (deg)", "transmitted_theta_hist.png")
save_hist(trans, "phi_deg", "Transmitted Protons: Phi", "Phi (deg)", "transmitted_phi_hist.png")

save_hist(back, "kinetic_energy_MeV", "Backscattered Protons: Kinetic Energy", "Kinetic Energy (MeV)", "backscattered_energy_hist.png")
save_hist(back, "theta_deg", "Backscattered Protons: Theta", "Theta (deg)", "backscattered_theta_hist.png")
save_hist(back, "phi_deg", "Backscattered Protons: Phi", "Phi (deg)", "backscattered_phi_hist.png")

# =========================
# Angle bin counts
# =========================
theta_bins = np.arange(0, 181, 1)

def save_angle_distribution(data, name):
    if len(data) == 0:
        return
    counts, edges = np.histogram(data["theta_deg"], bins=theta_bins)
    centers = 0.5 * (edges[:-1] + edges[1:])
    out_df = pd.DataFrame({
        "theta_bin_center_deg": centers,
        "counts": counts
    })
    out_df.to_csv(output_dir / f"{name}_theta_distribution.csv", index=False)

save_angle_distribution(trans, "transmitted")
save_angle_distribution(back, "backscattered")
save_angle_distribution(df, "all")

# =========================
# Scatter plots
# =========================
def save_scatter(data, xcol, ycol, title, xlabel, ylabel, filename):
    if len(data) == 0:
        return
    plt.figure(figsize=(7,5))
    plt.scatter(data[xcol], data[ycol], s=10)
    plt.xlabel(xlabel)
    plt.ylabel(ylabel)
    plt.title(title)
    plt.tight_layout()
    plt.savefig(output_dir / filename, dpi=300)
    plt.close()

save_scatter(trans, "theta_deg", "kinetic_energy_MeV",
             "Transmitted Protons: Energy vs Theta",
             "Theta (deg)", "Kinetic Energy (MeV)",
             "transmitted_energy_vs_theta.png")

save_scatter(back, "theta_deg", "kinetic_energy_MeV",
             "Backscattered Protons: Energy vs Theta",
             "Theta (deg)", "Kinetic Energy (MeV)",
             "backscattered_energy_vs_theta.png")

print(f"\nAnalysis complete. Files saved in: {output_dir.resolve()}")
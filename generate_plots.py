#!/usr/bin/env python3
"""
MT25082 - Operating Systems Assignment
Plot Generation Script for Part C and Part D

This script reads CSV data and generates visualization plots.
Run this whenever CSV data is updated to regenerate plots.

Usage:
    python3 generate_plots.py
    
Output:
    - MT25082_Part_C_plot.png
    - MT25082_Part_D_plot.png
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import sys
import os

# Set style for better-looking plots
plt.style.use('seaborn-v0_8-darkgrid')

def check_file_exists(filename):
    """Check if CSV file exists"""
    if not os.path.exists(filename):
        print(f"ERROR: File '{filename}' not found!")
        print(f"Please ensure the CSV file is in the current directory.")
        return False
    return True

def generate_part_c_plot():
    """Generate plot for Part C results"""
    csv_file = 'MT25082_Part_C_CSV.csv'
    output_file = 'MT25082_Part_C_plot.png'
    
    print(f"Generating Part C plot from {csv_file}...")
    
    if not check_file_exists(csv_file):
        return False
    
    # Read CSV data
    df = pd.read_csv(csv_file)
    
    # Extract program type and workload from combined column
    df['Program'] = df['Program_Function'].str.split('+').str[0]
    df['Workload'] = df['Program_Function'].str.split('+').str[1]
    
    # Convert CPU_Percent to numeric (remove % if present)
    df['CPU_Percent'] = pd.to_numeric(df['CPU_Percent'], errors='coerce')
    
    # Convert Execution_Time to numeric (remove 's' if present)
    df['Execution_Time'] = df['Execution_Time'].astype(str).str.replace('s', '').astype(float)
    
    # Create figure with subplots
    fig, axes = plt.subplots(2, 2, figsize=(15, 10))
    fig.suptitle('Part C: Performance Comparison - Process vs Thread', 
                 fontsize=16, fontweight='bold')
    
    # Color scheme
    colors = {'Process': '#2E86AB', 'Thread': '#A23B72'}
    workloads = ['cpu', 'mem', 'io']
    
    # Plot 1: CPU Utilization by Workload
    ax1 = axes[0, 0]
    x = np.arange(len(workloads))
    width = 0.35
    
    process_cpu = [df[(df['Program'] == 'Process') & (df['Workload'] == w)]['CPU_Percent'].values[0] 
                   for w in workloads]
    thread_cpu = [df[(df['Program'] == 'Thread') & (df['Workload'] == w)]['CPU_Percent'].values[0] 
                  for w in workloads]
    
    ax1.bar(x - width/2, process_cpu, width, label='Process', color=colors['Process'], alpha=0.8)
    ax1.bar(x + width/2, thread_cpu, width, label='Thread', color=colors['Thread'], alpha=0.8)
    
    ax1.set_xlabel('Workload Type', fontweight='bold')
    ax1.set_ylabel('CPU Utilization (%)', fontweight='bold')
    ax1.set_title('CPU Utilization by Workload Type')
    ax1.set_xticks(x)
    ax1.set_xticklabels(['CPU', 'Memory', 'I/O'])
    ax1.legend()
    ax1.grid(axis='y', alpha=0.3)
    
    # Add value labels on bars
    for i, v in enumerate(process_cpu):
        ax1.text(i - width/2, v + 5, f'{v:.1f}%', ha='center', va='bottom', fontsize=9)
    for i, v in enumerate(thread_cpu):
        ax1.text(i + width/2, v + 5, f'{v:.1f}%', ha='center', va='bottom', fontsize=9)
    
    # Plot 2: Execution Time by Workload
    ax2 = axes[0, 1]
    
    process_time = [df[(df['Program'] == 'Process') & (df['Workload'] == w)]['Execution_Time'].values[0] 
                    for w in workloads]
    thread_time = [df[(df['Program'] == 'Thread') & (df['Workload'] == w)]['Execution_Time'].values[0] 
                   for w in workloads]
    
    ax2.bar(x - width/2, process_time, width, label='Process', color=colors['Process'], alpha=0.8)
    ax2.bar(x + width/2, thread_time, width, label='Thread', color=colors['Thread'], alpha=0.8)
    
    ax2.set_xlabel('Workload Type', fontweight='bold')
    ax2.set_ylabel('Execution Time (seconds)', fontweight='bold')
    ax2.set_title('Execution Time by Workload Type')
    ax2.set_xticks(x)
    ax2.set_xticklabels(['CPU', 'Memory', 'I/O'])
    ax2.legend()
    ax2.grid(axis='y', alpha=0.3)
    
    # Add value labels
    for i, v in enumerate(process_time):
        ax2.text(i - width/2, v + 1, f'{v:.1f}s', ha='center', va='bottom', fontsize=9)
    for i, v in enumerate(thread_time):
        ax2.text(i + width/2, v + 1, f'{v:.1f}s', ha='center', va='bottom', fontsize=9)
    
    # Plot 3: Memory Usage by Workload
    ax3 = axes[1, 0]
    
    process_mem = [df[(df['Program'] == 'Process') & (df['Workload'] == w)]['Memory_MB'].values[0] 
                   for w in workloads]
    thread_mem = [df[(df['Program'] == 'Thread') & (df['Workload'] == w)]['Memory_MB'].values[0] 
                  for w in workloads]
    
    ax3.bar(x - width/2, process_mem, width, label='Process', color=colors['Process'], alpha=0.8)
    ax3.bar(x + width/2, thread_mem, width, label='Thread', color=colors['Thread'], alpha=0.8)
    
    ax3.set_xlabel('Workload Type', fontweight='bold')
    ax3.set_ylabel('Memory Usage (MB)', fontweight='bold')
    ax3.set_title('Memory Usage by Workload Type')
    ax3.set_xticks(x)
    ax3.set_xticklabels(['CPU', 'Memory', 'I/O'])
    ax3.legend()
    ax3.grid(axis='y', alpha=0.3)
    
    # Add value labels
    for i, v in enumerate(process_mem):
        if v > 0:
            ax3.text(i - width/2, v + 0.5, f'{v:.1f}', ha='center', va='bottom', fontsize=9)
    for i, v in enumerate(thread_mem):
        if v > 0:
            ax3.text(i + width/2, v + 0.5, f'{v:.1f}', ha='center', va='bottom', fontsize=9)
    
    # Plot 4: I/O Operations by Workload
    ax4 = axes[1, 1]
    
    process_io = [df[(df['Program'] == 'Process') & (df['Workload'] == w)]['IO_Ops_Per_Sec'].values[0] 
                  for w in workloads]
    thread_io = [df[(df['Program'] == 'Thread') & (df['Workload'] == w)]['IO_Ops_Per_Sec'].values[0] 
                 for w in workloads]
    
    ax4.bar(x - width/2, process_io, width, label='Process', color=colors['Process'], alpha=0.8)
    ax4.bar(x + width/2, thread_io, width, label='Thread', color=colors['Thread'], alpha=0.8)
    
    ax4.set_xlabel('Workload Type', fontweight='bold')
    ax4.set_ylabel('I/O Operations per Second', fontweight='bold')
    ax4.set_title('I/O Operations by Workload Type')
    ax4.set_xticks(x)
    ax4.set_xticklabels(['CPU', 'Memory', 'I/O'])
    ax4.legend()
    ax4.grid(axis='y', alpha=0.3)
    
    # Add value labels
    for i, v in enumerate(process_io):
        ax4.text(i - width/2, v + 5, f'{v:.1f}', ha='center', va='bottom', fontsize=9)
    for i, v in enumerate(thread_io):
        ax4.text(i + width/2, v + 5, f'{v:.1f}', ha='center', va='bottom', fontsize=9)
    
    plt.tight_layout()
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    print(f"✓ Part C plot saved to: {output_file}")
    plt.close()
    
    return True

def generate_part_d_plot():
    """Generate plot for Part D results"""
    csv_file = 'MT25082_Part_D_CSV.csv'
    output_file = 'MT25082_Part_D_plot.png'
    
    print(f"Generating Part D plot from {csv_file}...")
    
    if not check_file_exists(csv_file):
        return False
    
    # Read CSV data
    df = pd.read_csv(csv_file)
    
    # Convert Execution_Time to numeric
    df['Execution_Time'] = pd.to_numeric(df['Execution_Time'], errors='coerce')
    df['CPU_Percent'] = pd.to_numeric(df['CPU_Percent'], errors='coerce')
    
    # Create figure with subplots
    fig, axes = plt.subplots(2, 3, figsize=(18, 10))
    fig.suptitle('Part D: Scalability Analysis - Process vs Thread', 
                 fontsize=16, fontweight='bold')
    
    workloads = ['cpu', 'mem', 'io']
    colors = {'process': '#2E86AB', 'thread': '#A23B72'}
    
    # Top row: CPU Utilization vs Worker Count
    for idx, workload in enumerate(workloads):
        ax = axes[0, idx]
        
        # Filter data for this workload
        process_data = df[(df['Program_Type'] == 'process') & (df['Workload'] == workload)]
        thread_data = df[(df['Program_Type'] == 'thread') & (df['Workload'] == workload)]
        
        # Plot lines
        ax.plot(process_data['Num_Workers'], process_data['CPU_Percent'], 
                marker='o', linewidth=2, markersize=8, 
                label='Process', color=colors['process'])
        ax.plot(thread_data['Num_Workers'], thread_data['CPU_Percent'], 
                marker='s', linewidth=2, markersize=8,
                label='Thread', color=colors['thread'])
        
        ax.set_xlabel('Number of Workers', fontweight='bold')
        ax.set_ylabel('CPU Utilization (%)', fontweight='bold')
        ax.set_title(f'{workload.upper()} Workload - CPU Utilization')
        ax.legend()
        ax.grid(True, alpha=0.3)
        
        # Set x-axis to show all worker counts
        all_workers = sorted(df[df['Workload'] == workload]['Num_Workers'].unique())
        ax.set_xticks(all_workers)
    
    # Bottom row: Execution Time vs Worker Count
    for idx, workload in enumerate(workloads):
        ax = axes[1, idx]
        
        # Filter data for this workload
        process_data = df[(df['Program_Type'] == 'process') & (df['Workload'] == workload)]
        thread_data = df[(df['Program_Type'] == 'thread') & (df['Workload'] == workload)]
        
        # Plot lines
        ax.plot(process_data['Num_Workers'], process_data['Execution_Time'], 
                marker='o', linewidth=2, markersize=8,
                label='Process', color=colors['process'])
        ax.plot(thread_data['Num_Workers'], thread_data['Execution_Time'], 
                marker='s', linewidth=2, markersize=8,
                label='Thread', color=colors['thread'])
        
        ax.set_xlabel('Number of Workers', fontweight='bold')
        ax.set_ylabel('Execution Time (seconds)', fontweight='bold')
        ax.set_title(f'{workload.upper()} Workload - Execution Time')
        ax.legend()
        ax.grid(True, alpha=0.3)
        
        # Set x-axis to show all worker counts
        all_workers = sorted(df[df['Workload'] == workload]['Num_Workers'].unique())
        ax.set_xticks(all_workers)
    
    plt.tight_layout()
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    print(f"✓ Part D plot saved to: {output_file}")
    plt.close()
    
    return True

def main():
    """Main function to generate all plots"""
    print("="*60)
    print("MT25082 - Plot Generation Script")
    print("="*60)
    print()
    
    # Check if required packages are installed
    try:
        import pandas
        import matplotlib
    except ImportError as e:
        print("ERROR: Required Python packages not installed!")
        print("Please install: pip3 install pandas matplotlib")
        print(f"Details: {e}")
        return 1
    
    success = True
    
    # Generate Part C plot
    if not generate_part_c_plot():
        print("✗ Failed to generate Part C plot")
        success = False
    print()
    
    # Generate Part D plot
    if not generate_part_d_plot():
        print("✗ Failed to generate Part D plot")
        success = False
    print()
    
    if success:
        print("="*60)
        print("✓ All plots generated successfully!")
        print("="*60)
        return 0
    else:
        print("="*60)
        print("✗ Some plots failed to generate. Check errors above.")
        print("="*60)
        return 1

if __name__ == "__main__":
    sys.exit(main())

"""
Embedded System Simulator - Visualization & Analysis Tool
Python-based GUI for visualizing simulation results
No C++ compiler needed for this tool!
"""

import tkinter as tk
from tkinter import ttk, filedialog, messagebox
import matplotlib.pyplot as plt
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
import pandas as pd
import numpy as np
from pathlib import Path

class SimulatorGUI:
    def __init__(self, root):
        self.root = root
        self.root.title("Embedded System Simulator - Analysis Tool")
        self.root.geometry("1200x800")
        
        self.data = None
        self.current_file = None
        
        self.create_widgets()
        
    def create_widgets(self):
        # Menu bar
        menubar = tk.Menu(self.root)
        self.root.config(menu=menubar)
        
        file_menu = tk.Menu(menubar, tearoff=0)
        menubar.add_cascade(label="File", menu=file_menu)
        file_menu.add_command(label="Load CSV Data", command=self.load_data)
        file_menu.add_command(label="Export Graph", command=self.export_graph)
        file_menu.add_separator()
        file_menu.add_command(label="Exit", command=self.root.quit)
        
        analysis_menu = tk.Menu(menubar, tearoff=0)
        menubar.add_cascade(label="Analysis", menu=analysis_menu)
        analysis_menu.add_command(label="Statistics", command=self.show_statistics)
        analysis_menu.add_command(label="FFT Analysis", command=self.show_fft)
        analysis_menu.add_command(label="Compare Data", command=self.compare_data)
        
        # Top frame - controls
        control_frame = ttk.Frame(self.root, padding="10")
        control_frame.pack(side=tk.TOP, fill=tk.X)
        
        ttk.Button(control_frame, text="Load Data", command=self.load_data).pack(side=tk.LEFT, padx=5)
        ttk.Button(control_frame, text="Plot Time Series", command=self.plot_time_series).pack(side=tk.LEFT, padx=5)
        ttk.Button(control_frame, text="Plot Histogram", command=self.plot_histogram).pack(side=tk.LEFT, padx=5)
        ttk.Button(control_frame, text="Statistics", command=self.show_statistics).pack(side=tk.LEFT, padx=5)
        
        ttk.Label(control_frame, text="Current File:").pack(side=tk.LEFT, padx=20)
        self.file_label = ttk.Label(control_frame, text="No file loaded", foreground="red")
        self.file_label.pack(side=tk.LEFT)
        
        # Notebook for tabs
        self.notebook = ttk.Notebook(self.root)
        self.notebook.pack(fill=tk.BOTH, expand=True, padx=10, pady=10)
        
        # Tab 1: Plot
        self.plot_frame = ttk.Frame(self.notebook)
        self.notebook.add(self.plot_frame, text="Visualization")
        
        # Tab 2: Data table
        self.data_frame = ttk.Frame(self.notebook)
        self.notebook.add(self.data_frame, text="Data Table")
        
        # Tab 3: Statistics
        self.stats_frame = ttk.Frame(self.notebook)
        self.notebook.add(self.stats_frame, text="Statistics")
        
        # Status bar
        self.status = ttk.Label(self.root, text="Ready", relief=tk.SUNKEN, anchor=tk.W)
        self.status.pack(side=tk.BOTTOM, fill=tk.X)
        
    def load_data(self):
        file_path = filedialog.askopenfilename(
            title="Select CSV Data File",
            filetypes=[("CSV files", "*.csv"), ("All files", "*.*")]
        )
        
        if not file_path:
            return
            
        try:
            self.data = pd.read_csv(file_path)
            self.current_file = Path(file_path).name
            self.file_label.config(text=self.current_file, foreground="green")
            self.status.config(text=f"Loaded: {self.current_file} ({len(self.data)} rows)")
            
            self.show_data_table()
            self.plot_time_series()
            
            messagebox.showinfo("Success", f"Loaded {len(self.data)} data points from {self.current_file}")
            
        except Exception as e:
            messagebox.showerror("Error", f"Failed to load data: {str(e)}")
            
    def show_data_table(self):
        # Clear previous table
        for widget in self.data_frame.winfo_children():
            widget.destroy()
            
        if self.data is None:
            ttk.Label(self.data_frame, text="No data loaded").pack()
            return
            
        # Create treeview
        tree = ttk.Treeview(self.data_frame, columns=list(self.data.columns), show='headings')
        
        # Add scrollbars
        vsb = ttk.Scrollbar(self.data_frame, orient="vertical", command=tree.yview)
        hsb = ttk.Scrollbar(self.data_frame, orient="horizontal", command=tree.xview)
        tree.configure(yscrollcommand=vsb.set, xscrollcommand=hsb.set)
        
        # Column headings
        for col in self.data.columns:
            tree.heading(col, text=col)
            tree.column(col, width=100)
            
        # Insert data
        for idx, row in self.data.iterrows():
            tree.insert('', 'end', values=list(row))
            
        # Pack
        tree.grid(row=0, column=0, sticky='nsew')
        vsb.grid(row=0, column=1, sticky='ns')
        hsb.grid(row=1, column=0, sticky='ew')
        
        self.data_frame.grid_rowconfigure(0, weight=1)
        self.data_frame.grid_columnconfigure(0, weight=1)
        
    def plot_time_series(self):
        if self.data is None:
            messagebox.showwarning("Warning", "Please load data first!")
            return
            
        # Clear previous plot
        for widget in self.plot_frame.winfo_children():
            widget.destroy()
            
        fig, axes = plt.subplots(len(self.data.columns), 1, figsize=(10, 2*len(self.data.columns)))
        if len(self.data.columns) == 1:
            axes = [axes]
            
        for idx, col in enumerate(self.data.columns):
            axes[idx].plot(self.data[col], linewidth=1.5)
            axes[idx].set_ylabel(col)
            axes[idx].grid(True, alpha=0.3)
            axes[idx].set_title(f"{col} vs Time")
            
        axes[-1].set_xlabel("Sample Index")
        fig.tight_layout()
        
        canvas = FigureCanvasTkAgg(fig, master=self.plot_frame)
        canvas.draw()
        canvas.get_tk_widget().pack(fill=tk.BOTH, expand=True)
        
        self.status.config(text="Time series plot generated")
        
    def plot_histogram(self):
        if self.data is None:
            messagebox.showwarning("Warning", "Please load data first!")
            return
            
        # Clear previous plot
        for widget in self.plot_frame.winfo_children():
            widget.destroy()
            
        fig, axes = plt.subplots(1, len(self.data.columns), figsize=(4*len(self.data.columns), 4))
        if len(self.data.columns) == 1:
            axes = [axes]
            
        for idx, col in enumerate(self.data.columns):
            axes[idx].hist(self.data[col], bins=30, alpha=0.7, edgecolor='black')
            axes[idx].set_xlabel(col)
            axes[idx].set_ylabel("Frequency")
            axes[idx].set_title(f"Distribution of {col}")
            axes[idx].grid(True, alpha=0.3)
            
        fig.tight_layout()
        
        canvas = FigureCanvasTkAgg(fig, master=self.plot_frame)
        canvas.draw()
        canvas.get_tk_widget().pack(fill=tk.BOTH, expand=True)
        
        self.status.config(text="Histogram generated")
        
    def show_statistics(self):
        if self.data is None:
            messagebox.showwarning("Warning", "Please load data first!")
            return
            
        # Clear previous stats
        for widget in self.stats_frame.winfo_children():
            widget.destroy()
            
        # Create text widget
        text = tk.Text(self.stats_frame, wrap=tk.WORD, font=("Courier", 10))
        scrollbar = ttk.Scrollbar(self.stats_frame, command=text.yview)
        text.configure(yscrollcommand=scrollbar.set)
        
        text.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)
        scrollbar.pack(side=tk.RIGHT, fill=tk.Y)
        
        # Generate statistics
        stats_text = f"=== STATISTICAL ANALYSIS ===\n\n"
        stats_text += f"File: {self.current_file}\n"
        stats_text += f"Total Samples: {len(self.data)}\n\n"
        
        for col in self.data.columns:
            stats_text += f"--- {col} ---\n"
            stats_text += f"  Mean:     {self.data[col].mean():.6f}\n"
            stats_text += f"  Median:   {self.data[col].median():.6f}\n"
            stats_text += f"  Std Dev:  {self.data[col].std():.6f}\n"
            stats_text += f"  Min:      {self.data[col].min():.6f}\n"
            stats_text += f"  Max:      {self.data[col].max():.6f}\n"
            stats_text += f"  Range:    {self.data[col].max() - self.data[col].min():.6f}\n\n"
            
        text.insert('1.0', stats_text)
        text.configure(state='disabled')
        
        self.status.config(text="Statistics calculated")
        
    def show_fft(self):
        if self.data is None:
            messagebox.showwarning("Warning", "Please load data first!")
            return
            
        # Clear previous plot
        for widget in self.plot_frame.winfo_children():
            widget.destroy()
            
        fig, axes = plt.subplots(len(self.data.columns), 1, figsize=(10, 3*len(self.data.columns)))
        if len(self.data.columns) == 1:
            axes = [axes]
            
        for idx, col in enumerate(self.data.columns):
            # Compute FFT
            fft = np.fft.fft(self.data[col])
            freq = np.fft.fftfreq(len(self.data[col]))
            
            # Plot positive frequencies only
            mask = freq > 0
            axes[idx].plot(freq[mask], np.abs(fft[mask]))
            axes[idx].set_xlabel("Frequency")
            axes[idx].set_ylabel("Magnitude")
            axes[idx].set_title(f"FFT of {col}")
            axes[idx].grid(True, alpha=0.3)
            
        fig.tight_layout()
        
        canvas = FigureCanvasTkAgg(fig, master=self.plot_frame)
        canvas.draw()
        canvas.get_tk_widget().pack(fill=tk.BOTH, expand=True)
        
        self.status.config(text="FFT analysis complete")
        
    def compare_data(self):
        if self.data is None:
            messagebox.showwarning("Warning", "Please load data first!")
            return
            
        file_path = filedialog.askopenfilename(
            title="Select CSV Data File to Compare",
            filetypes=[("CSV files", "*.csv"), ("All files", "*.*")]
        )
        
        if not file_path:
            return
            
        try:
            data2 = pd.read_csv(file_path)
            
            # Clear previous plot
            for widget in self.plot_frame.winfo_children():
                widget.destroy()
                
            # Find common columns
            common_cols = list(set(self.data.columns) & set(data2.columns))
            
            if not common_cols:
                messagebox.showerror("Error", "No common columns found!")
                return
                
            fig, axes = plt.subplots(len(common_cols), 1, figsize=(10, 3*len(common_cols)))
            if len(common_cols) == 1:
                axes = [axes]
                
            for idx, col in enumerate(common_cols):
                axes[idx].plot(self.data[col], label=self.current_file, linewidth=1.5)
                axes[idx].plot(data2[col], label=Path(file_path).name, linewidth=1.5, linestyle='--')
                axes[idx].set_ylabel(col)
                axes[idx].set_title(f"Comparison: {col}")
                axes[idx].legend()
                axes[idx].grid(True, alpha=0.3)
                
            axes[-1].set_xlabel("Sample Index")
            fig.tight_layout()
            
            canvas = FigureCanvasTkAgg(fig, master=self.plot_frame)
            canvas.draw()
            canvas.get_tk_widget().pack(fill=tk.BOTH, expand=True)
            
            self.status.config(text=f"Comparing {self.current_file} with {Path(file_path).name}")
            
        except Exception as e:
            messagebox.showerror("Error", f"Failed to compare: {str(e)}")
            
    def export_graph(self):
        if self.data is None:
            messagebox.showwarning("Warning", "No data to export!")
            return
            
        file_path = filedialog.asksaveasfilename(
            title="Save Graph As",
            defaultextension=".png",
            filetypes=[("PNG files", "*.png"), ("PDF files", "*.pdf"), ("All files", "*.*")]
        )
        
        if file_path:
            try:
                # Get current figure from plot_frame
                for widget in self.plot_frame.winfo_children():
                    if isinstance(widget, tk.Canvas):
                        widget.figure.savefig(file_path, dpi=300, bbox_inches='tight')
                        messagebox.showinfo("Success", f"Graph exported to {file_path}")
                        return
                        
                messagebox.showwarning("Warning", "No graph to export!")
                
            except Exception as e:
                messagebox.showerror("Error", f"Export failed: {str(e)}")

def main():
    root = tk.Tk()
    app = SimulatorGUI(root)
    root.mainloop()

if __name__ == "__main__":
    main()

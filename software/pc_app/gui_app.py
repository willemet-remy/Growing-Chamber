"""
Growing Chamber Valve Controller - Desktop Companion GUI
Built with Python Tkinter for cross-platform lab deployment (Windows, Linux, macOS).
Features:
- USB Serial (COM port) & Wi-Fi REST connection modes
- Live 12-channel SMC Manifold visualization
- Automated sampling cycle controls (Start, Pause, Resume, Stop)
- Parameter configuration & NVS Flash synchronization
- Synchronized measurement logging to CSV in data/raw/
"""

import os
import csv
import time
import datetime
import threading
import tkinter as tk
from tkinter import ttk, messagebox, filedialog
from typing import Optional

from valve_client import SerialValveClient, RestValveClient, ValveClientBase


class GrowingChamberGUI:
    def __init__(self, root: tk.Tk):
        self.root = root
        self.root.title("Growing Chamber Valve Controller | SENSE V2.0")
        self.root.geometry("980x740")
        self.root.minsize(860, 640)

        # Apply clean dark theme
        self.style = ttk.Style()
        self.style.theme_use("clam")
        self._configure_styles()

        self.client: Optional[ValveClientBase] = None
        self.is_connected = False
        self.polling = False
        self.poll_thread: Optional[threading.Thread] = None

        # Data logging state
        self.logging_enabled = tk.BooleanVar(value=True)
        self.log_filepath: Optional[str] = None
        self.last_logged_phase = ""
        self.last_logged_valve = 0

        self._build_ui()
        self._refresh_ports()

    def _configure_styles(self):
        bg_dark = "#0f172a"
        card_bg = "#1e293b"
        text_fg = "#f8fafc"
        accent_blue = "#38bdf8"

        self.root.configure(bg=bg_dark)
        self.style.configure(".", background=bg_dark, foreground=text_fg, font=("Segoe UI", 9))
        self.style.configure("TFrame", background=bg_dark)
        self.style.configure("Card.TFrame", background=card_bg, relief="flat")
        self.style.configure("TLabel", background=bg_dark, foreground=text_fg)
        self.style.configure("Card.TLabel", background=card_bg, foreground=text_fg)
        self.style.configure("CardTitle.TLabel", background=card_bg, foreground=accent_blue, font=("Segoe UI", 11, "bold"))
        self.style.configure("HeroTimer.TLabel", background=card_bg, foreground="#38bdf8", font=("Consolas", 32, "bold"))
        self.style.configure("HeroPhase.TLabel", background=card_bg, foreground="#ffffff", font=("Segoe UI", 14, "bold"))
        self.style.configure("TButton", font=("Segoe UI", 9, "bold"), padding=6)
        self.style.configure("TCheckbutton", background=card_bg, foreground=text_fg)

    def _build_ui(self):
        # Top Connection Bar
        conn_frame = ttk.Frame(self.root, style="Card.TFrame", padding=12)
        conn_frame.pack(fill="x", padx=16, pady=8)

        ttk.Label(conn_frame, text="Connection Mode:", style="Card.TLabel", font=("Segoe UI", 9, "bold")).pack(side="left", padx=4)
        self.conn_mode = tk.StringVar(value="Serial")
        ttk.Radiobutton(conn_frame, text="USB Serial", variable=self.conn_mode, value="Serial",
                        command=self._on_conn_mode_changed).pack(side="left", padx=4)
        ttk.Radiobutton(conn_frame, text="Wi-Fi (REST)", variable=self.conn_mode, value="WiFi",
                        command=self._on_conn_mode_changed).pack(side="left", padx=4)

        # Serial widgets
        self.serial_box_frame = ttk.Frame(conn_frame, style="Card.TFrame")
        self.serial_box_frame.pack(side="left", padx=12)
        ttk.Label(self.serial_box_frame, text="Port:", style="Card.TLabel").pack(side="left", padx=4)
        self.port_combo = ttk.Combobox(self.serial_box_frame, width=12, state="readonly")
        self.port_combo.pack(side="left", padx=4)
        ttk.Button(self.serial_box_frame, text="↻", width=3, command=self._refresh_ports).pack(side="left")

        # WiFi widgets
        self.wifi_box_frame = ttk.Frame(conn_frame, style="Card.TFrame")
        ttk.Label(self.wifi_box_frame, text="ESP32 URL:", style="Card.TLabel").pack(side="left", padx=4)
        self.url_entry = ttk.Entry(self.wifi_box_frame, width=22)
        self.url_entry.insert(0, "http://192.168.4.1")
        self.url_entry.pack(side="left", padx=4)

        self.btn_connect = tk.Button(conn_frame, text="Connect", bg="#10b981", fg="#000",
                                     font=("Segoe UI", 9, "bold"), padx=12, command=self._toggle_connection)
        self.btn_connect.pack(side="right", padx=6)
        self.lbl_status_badge = ttk.Label(conn_frame, text="DISCONNECTED", style="Card.TLabel", foreground="#94a3b8")
        self.lbl_status_badge.pack(side="right", padx=12)

        # Main Layout: 2 Columns
        main_panes = ttk.Frame(self.root)
        main_panes.pack(fill="both", expand=True, padx=16, pady=4)

        left_col = ttk.Frame(main_panes)
        left_col.pack(side="left", fill="both", expand=True, padx=(0, 8))

        right_col = ttk.Frame(main_panes)
        right_col.pack(side="right", fill="both", expand=True, padx=(8, 0))

        # 1. State & Hero Timer Card
        hero_card = ttk.Frame(left_col, style="Card.TFrame", padding=16)
        hero_card.pack(fill="x", pady=6)
        ttk.Label(hero_card, text="Sampling Cycle Status", style="CardTitle.TLabel").pack(anchor="w")

        self.lbl_hero_phase = ttk.Label(hero_card, text="STANDBY (IDLE)", style="HeroPhase.TLabel")
        self.lbl_hero_phase.pack(pady=(8, 0))
        self.lbl_hero_timer = ttk.Label(hero_card, text="00:00", style="HeroTimer.TLabel")
        self.lbl_hero_timer.pack()
        self.lbl_hero_detail = ttk.Label(hero_card, text="All valves safely closed.", style="Card.TLabel")
        self.lbl_hero_detail.pack(pady=(0, 10))

        btn_row = ttk.Frame(hero_card, style="Card.TFrame")
        btn_row.pack(fill="x", pady=4)
        self.btn_start = tk.Button(btn_row, text="▶ Start Cycle", bg="#10b981", fg="#000", font=("Segoe UI", 9, "bold"),
                                   padx=10, command=self._cmd_start)
        self.btn_start.pack(side="left", expand=True, fill="x", padx=3)
        self.btn_pause = tk.Button(btn_row, text="⏸ Pause", bg="#f59e0b", fg="#000", font=("Segoe UI", 9, "bold"),
                                   padx=10, command=self._cmd_pause)
        self.btn_pause.pack(side="left", expand=True, fill="x", padx=3)
        self.btn_resume = tk.Button(btn_row, text="⏵ Resume", bg="#64748b", fg="#fff", font=("Segoe UI", 9, "bold"),
                                    padx=10, command=self._cmd_resume)
        self.btn_resume.pack(side="left", expand=True, fill="x", padx=3)
        self.btn_stop = tk.Button(btn_row, text="⏹ Stop", bg="#ef4444", fg="#fff", font=("Segoe UI", 9, "bold"),
                                  padx=10, command=self._cmd_stop)
        self.btn_stop.pack(side="left", expand=True, fill="x", padx=3)

        # 2. Visual Manifold Card (12 Valves)
        manifold_card = ttk.Frame(left_col, style="Card.TFrame", padding=16)
        manifold_card.pack(fill="both", expand=True, pady=6)
        ttk.Label(manifold_card, text="SMC Manifold Valve Stations (Click to Manual Toggle)",
                  style="CardTitle.TLabel").pack(anchor="w", pady=(0, 8))

        grid_frame = ttk.Frame(manifold_card, style="Card.TFrame")
        grid_frame.pack(fill="both", expand=True)

        self.valve_buttons = {}
        for i in range(1, 13):
            r = (i - 1) // 4
            c = (i - 1) % 4
            btn = tk.Button(grid_frame, text=f"V{i}\nClosed", bg="#334155", fg="#f8fafc",
                            font=("Segoe UI", 8, "bold"), relief="raised", bd=2,
                            command=lambda ch=i: self._toggle_manual_valve(ch))
            btn.grid(row=r, column=c, padx=4, pady=4, sticky="nsew")
            grid_frame.grid_columnconfigure(c, weight=1)
            grid_frame.grid_rowconfigure(r, weight=1)
            self.valve_buttons[i] = btn

        # 3. Configuration Card (Right Column)
        cfg_card = ttk.Frame(right_col, style="Card.TFrame", padding=16)
        cfg_card.pack(fill="x", pady=6)
        ttk.Label(cfg_card, text="Cycle Configuration", style="CardTitle.TLabel").pack(anchor="w", pady=(0, 8))

        row1 = ttk.Frame(cfg_card, style="Card.TFrame")
        row1.pack(fill="x", pady=3)
        ttk.Label(row1, text="Flush Valve Channel:", style="Card.TLabel", width=22).pack(side="left")
        self.cfg_flush_ch = ttk.Combobox(row1, values=[str(i) for i in range(1, 13)], width=6, state="readonly")
        self.cfg_flush_ch.set("5")
        self.cfg_flush_ch.pack(side="left")

        row2 = ttk.Frame(cfg_card, style="Card.TFrame")
        row2.pack(fill="x", pady=3)
        ttk.Label(row2, text="Flush Duration (sec):", style="Card.TLabel", width=22).pack(side="left")
        self.cfg_flush_s = ttk.Spinbox(row2, from_=5, to=3600, width=8)
        self.cfg_flush_s.set("60")
        self.cfg_flush_s.pack(side="left")

        row3 = ttk.Frame(cfg_card, style="Card.TFrame")
        row3.pack(fill="x", pady=3)
        ttk.Label(row3, text="Sample Duration (sec):", style="Card.TLabel", width=22).pack(side="left")
        self.cfg_sample_s = ttk.Spinbox(row3, from_=5, to=7200, width=8)
        self.cfg_sample_s.set("180")
        self.cfg_sample_s.pack(side="left")

        row4 = ttk.Frame(cfg_card, style="Card.TFrame")
        row4.pack(fill="x", pady=3)
        ttk.Label(row4, text="Rest Duration (sec):", style="Card.TLabel", width=22).pack(side="left")
        self.cfg_rest_s = ttk.Spinbox(row4, from_=0, to=86400, width=8)
        self.cfg_rest_s.set("0")
        self.cfg_rest_s.pack(side="left")

        ttk.Label(cfg_card, text="Enabled Chamber Valves:", style="Card.TLabel").pack(anchor="w", pady=(6, 2))
        ch_box_frame = ttk.Frame(cfg_card, style="Card.TFrame")
        ch_box_frame.pack(fill="x", pady=2)
        self.chamber_check_vars = {}
        for i in range(1, 13):
            var = tk.BooleanVar(value=(i >= 6 and i <= 12)) # default active chambers 6..12
            cb = ttk.Checkbutton(ch_box_frame, text=f"V{i}", variable=var, style="TCheckbutton")
            cb.grid(row=(i-1)//6, column=(i-1)%6, padx=3, pady=2, sticky="w")
            self.chamber_check_vars[i] = var

        tk.Button(cfg_card, text="💾 Save & Upload Configuration", bg="#38bdf8", fg="#000",
                  font=("Segoe UI", 9, "bold"), command=self._upload_config).pack(fill="x", pady=(10, 2))

        # 4. Synchronized Data Logging Card (Right Column)
        log_card = ttk.Frame(right_col, style="Card.TFrame", padding=16)
        log_card.pack(fill="both", expand=True, pady=6)
        ttk.Label(log_card, text="Synchronized Analyzer Logger", style="CardTitle.TLabel").pack(anchor="w")

        log_opts = ttk.Frame(log_card, style="Card.TFrame")
        log_opts.pack(fill="x", pady=4)
        ttk.Checkbutton(log_opts, text="Log transitions to CSV (for Gas Analyzer sync)",
                        variable=self.logging_enabled, style="TCheckbutton").pack(side="left")

        self.txt_log = tk.Text(log_card, height=10, bg="#0f172a", fg="#f8fafc",
                               font=("Consolas", 8), relief="flat", wrap="word")
        self.txt_log.pack(fill="both", expand=True, pady=4)

    def _on_conn_mode_changed(self):
        if self.conn_mode.get() == "Serial":
            self.wifi_box_frame.pack_forget()
            self.serial_box_frame.pack(side="left", padx=12)
        else:
            self.serial_box_frame.pack_forget()
            self.wifi_box_frame.pack(side="left", padx=12)

    def _refresh_ports(self):
        ports = SerialValveClient.list_ports()
        self.port_combo['values'] = ports
        if ports:
            self.port_combo.current(0)

    def _toggle_connection(self):
        if not self.is_connected:
            mode = self.conn_mode.get()
            if mode == "Serial":
                port = self.port_combo.get()
                if not port:
                    messagebox.showerror("Error", "No Serial port selected.")
                    return
                try:
                    self.client = SerialValveClient(port)
                    if not self.client.connect():
                        messagebox.showerror("Error", f"Failed to connect on {port}.")
                        return
                except Exception as e:
                    messagebox.showerror("Error", str(e))
                    return
            else:
                url = self.url_entry.get().strip()
                if not url:
                    messagebox.showerror("Error", "No URL provided.")
                    return
                self.client = RestValveClient(url)

            self.is_connected = True
            self.btn_connect.config(text="Disconnect", bg="#ef4444", fg="#fff")
            self.lbl_status_badge.config(text="CONNECTED", foreground="#10b981")
            self._start_polling()
            self._init_csv_log()
            self._append_log("Connected to controller.")
        else:
            self._stop_polling()
            if isinstance(self.client, SerialValveClient):
                self.client.disconnect()
            self.client = None
            self.is_connected = False
            self.btn_connect.config(text="Connect", bg="#10b981", fg="#000")
            self.lbl_status_badge.config(text="DISCONNECTED", foreground="#94a3b8")
            self._append_log("Disconnected.")

    def _init_csv_log(self):
        # Create campaign data folder
        now = datetime.datetime.now()
        date_str = now.strftime("%Y-%m-%d")
        campaign_dir = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", "data", "raw", f"campaign_{date_str}"))
        os.makedirs(campaign_dir, exist_ok=True)
        time_str = now.strftime("%H%M%S")
        self.log_filepath = os.path.join(campaign_dir, f"valve_events_{time_str}.csv")

        with open(self.log_filepath, "w", newline="", encoding="utf-8") as f:
            writer = csv.writer(f)
            writer.writerow(["Timestamp_ISO", "State", "Active_Valve", "Chamber_Num",
                             "Total_Chambers", "Round_Num", "Remaining_Sec", "Elapsed_Sec"])
        self._append_log(f"Logger initialized: {os.path.basename(self.log_filepath)}")

    def _append_log(self, text: str):
        t = datetime.datetime.now().strftime("%H:%M:%S")
        self.txt_log.insert("end", f"[{t}] {text}\n")
        self.txt_log.see("end")

    def _start_polling(self):
        self.polling = True
        self.poll_thread = threading.Thread(target=self._poll_worker, daemon=True)
        self.poll_thread.start()

    def _stop_polling(self):
        self.polling = False

    def _poll_worker(self):
        while self.polling and self.client:
            try:
                st = self.client.get_status()
                if st:
                    self.root.after(0, self._update_ui_state, st)
            except Exception as e:
                pass
            time.sleep(1.0)

    def _update_ui_state(self, st: dict):
        state = st.get("state", "IDLE")
        active_valve = st.get("active_valve", 0)
        remaining = st.get("remaining_s", 0)
        chamber_num = st.get("chamber", st.get("current_chamber", 0))
        total_chambers = st.get("total_chambers", 0)
        round_num = st.get("round", st.get("cycle_count", 0))

        # Format countdown timer
        m = remaining // 60
        s = remaining % 60
        self.lbl_hero_timer.config(text=f"{m:02d}:{s:02d}")
        self.lbl_hero_phase.config(text=f"{state}")

        if state == "FLUSHING":
            self.lbl_hero_detail.config(text=f"Purging line (Valve {active_valve}) | Next: Chamber {chamber_num} of {total_chambers} | Round #{round_num}")
        elif state == "SAMPLING":
            self.lbl_hero_detail.config(text=f"Sampling Chamber {chamber_num} of {total_chambers} (Valve {active_valve}) | Round #{round_num}")
        elif state == "RESTING":
            self.lbl_hero_detail.config(text=f"Rest delay before next round | Round #{round_num} finished")
        elif state == "PAUSED":
            self.lbl_hero_detail.config(text="Cycle PAUSED. All valves closed.")
        elif state == "MANUAL":
            self.lbl_hero_detail.config(text=f"Manual test mode: Valve {active_valve} active.")
        else:
            self.lbl_hero_detail.config(text="System idle. Ready to start.")

        # Update valve grid buttons
        flush_ch = int(self.cfg_flush_ch.get() or 5)
        for ch, btn in self.valve_buttons.items():
            is_flush = (ch == flush_ch)
            if ch == active_valve:
                bg = "#06b6d4" if is_flush else "#10b981"
                txt = f"V{ch} [FLUSH]\nOPEN" if is_flush else f"V{ch}\nOPEN"
                btn.config(bg=bg, fg="#000", text=txt)
            else:
                bg = "#1e293b" if not is_flush else "#0e7490"
                txt = f"V{ch} [FLUSH]\nOff" if is_flush else f"V{ch}\nOff"
                btn.config(bg=bg, fg="#f8fafc", text=txt)

        # Log transition to CSV
        if self.logging_enabled.get() and self.log_filepath:
            if state != self.last_logged_phase or active_valve != self.last_logged_valve:
                self.last_logged_phase = state
                self.last_logged_valve = active_valve
                iso_ts = datetime.datetime.now().isoformat()
                with open(self.log_filepath, "a", newline="", encoding="utf-8") as f:
                    writer = csv.writer(f)
                    writer.writerow([iso_ts, state, active_valve, chamber_num,
                                     total_chambers, round_num, remaining, st.get("elapsed_s", 0)])
                self._append_log(f"Logged transition: {state} (Valve {active_valve})")

    def _cmd_start(self):
        if self.client:
            self.client.start_cycle()
            self._append_log("Sent START cycle command.")

    def _cmd_pause(self):
        if self.client:
            self.client.pause_cycle()
            self._append_log("Sent PAUSE cycle command.")

    def _cmd_resume(self):
        if self.client:
            self.client.resume_cycle()
            self._append_log("Sent RESUME cycle command.")

    def _cmd_stop(self):
        if self.client:
            self.client.stop_cycle()
            self._append_log("Sent STOP cycle command.")

    def _toggle_manual_valve(self, ch: int):
        if not self.client:
            messagebox.showwarning("Not Connected", "Please connect to the ESP32 first.")
            return
        btn = self.valve_buttons[ch]
        is_open = "OPEN" in btn.cget("text")
        if is_open:
            self.client.close_all()
            self._append_log(f"Manual close all valves.")
        else:
            self.client.manual_open(ch)
            self._append_log(f"Manual open Valve {ch}.")

    def _upload_config(self):
        if not self.client:
            messagebox.showwarning("Not Connected", "Please connect to the ESP32 first.")
            return
        try:
            flush_ch = int(self.cfg_flush_ch.get())
            flush_s = int(self.cfg_flush_s.get())
            sample_s = int(self.cfg_sample_s.get())
            rest_s = int(self.cfg_rest_s.get())

            mask = 0
            for i in range(1, 13):
                if self.chamber_check_vars[i].get() and i != flush_ch:
                    mask |= (1 << (i - 1))

            ok = self.client.update_config(flush_ch, mask, flush_s, sample_s, rest_s, 0)
            if ok:
                messagebox.showinfo("Success", "Configuration uploaded to ESP32 Flash successfully.")
                self._append_log("Configuration updated in ESP32 Flash.")
            else:
                messagebox.showerror("Error", "Failed to update configuration.")
        except Exception as e:
            messagebox.showerror("Error", str(e))


def main():
    root = tk.Tk()
    app = GrowingChamberGUI(root)
    root.mainloop()


if __name__ == "__main__":
    main()

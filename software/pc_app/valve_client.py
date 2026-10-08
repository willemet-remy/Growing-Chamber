"""
Growing Chamber Valve Controller - Python Client API
Supports communication with the ESP32 controller via:
1. USB Serial (Direct COM port)
2. HTTP REST API (Over Wi-Fi Access Point or LAN)
"""

import json
import time
from typing import Optional, Dict, Any

try:
    import serial
    import serial.tools.list_ports
except ImportError:
    serial = None

try:
    import urllib.request
    import urllib.error
except ImportError:
    urllib = None


class ValveClientBase:
    """Base class defining standard interface for valve control."""
    def get_status(self) -> Dict[str, Any]:
        raise NotImplementedError

    def start_cycle(self) -> bool:
        raise NotImplementedError

    def pause_cycle(self) -> bool:
        raise NotImplementedError

    def resume_cycle(self) -> bool:
        raise NotImplementedError

    def stop_cycle(self) -> bool:
        raise NotImplementedError

    def manual_open(self, channel: int) -> bool:
        raise NotImplementedError

    def close_all(self) -> bool:
        raise NotImplementedError

    def update_config(self, flush_ch: int, active_mask: int,
                      flush_s: int, sample_s: int, rest_s: int, max_cycles: int) -> bool:
        raise NotImplementedError


class SerialValveClient(ValveClientBase):
    """Communicates with ESP32 via USB Serial."""

    def __init__(self, port: str, baudrate: int = 115200, timeout: float = 1.0):
        if serial is None:
            raise RuntimeError("pyserial package is required for serial communication. Install via 'pip install pyserial'.")
        self.port = port
        self.baudrate = baudrate
        self.timeout = timeout
        self.ser: Optional[serial.Serial] = None

    def connect(self) -> bool:
        try:
            self.ser = serial.Serial(self.port, self.baudrate, timeout=self.timeout)
            time.sleep(1.5) # Wait for ESP32 serial reset
            self.ser.reset_input_buffer()
            return True
        except Exception as e:
            print(f"[SerialValveClient] Connection error on {self.port}: {e}")
            self.ser = None
            return False

    def disconnect(self):
        if self.ser and self.ser.is_open:
            self.ser.close()
        self.ser = None

    def is_connected(self) -> bool:
        return self.ser is not None and self.ser.is_open

    def _send_cmd(self, cmd: str) -> str:
        if not self.is_connected():
            raise ConnectionError("Serial port not connected.")
        self.ser.write((cmd.strip() + "\n").encode('utf-8'))
        response_lines = []
        start = time.time()
        while time.time() - start < self.timeout:
            line = self.ser.readline().decode('utf-8', errors='ignore').strip()
            if line:
                response_lines.append(line)
                if line.startswith("OK:") or line.startswith("ERROR:") or line.startswith("{"):
                    break
        return "\n".join(response_lines)

    def get_status(self) -> Dict[str, Any]:
        if not self.is_connected():
            return {}
        self.ser.write(b"JSON\n")
        start = time.time()
        while time.time() - start < self.timeout:
            line = self.ser.readline().decode('utf-8', errors='ignore').strip()
            if line.startswith("{") and line.endswith("}"):
                try:
                    return json.loads(line)
                except json.JSONDecodeError:
                    pass
        return {}

    def start_cycle(self) -> bool:
        return "OK" in self._send_cmd("START")

    def pause_cycle(self) -> bool:
        return "OK" in self._send_cmd("PAUSE")

    def resume_cycle(self) -> bool:
        return "OK" in self._send_cmd("RESUME")

    def stop_cycle(self) -> bool:
        return "OK" in self._send_cmd("STOP")

    def manual_open(self, channel: int) -> bool:
        return "OK" in self._send_cmd(f"VALVE {channel}")

    def close_all(self) -> bool:
        return "OK" in self._send_cmd("VALVE 0")

    def update_config(self, flush_ch: int, active_mask: int,
                      flush_s: int, sample_s: int, rest_s: int, max_cycles: int) -> bool:
        r1 = self._send_cmd(f"SET FLUSH {flush_ch}")
        r2 = self._send_cmd(f"SET T_FLUSH {flush_s}")
        r3 = self._send_cmd(f"SET T_SAMPLE {sample_s}")
        r4 = self._send_cmd(f"SET T_REST {rest_s}")
        return all("OK" in r for r in [r1, r2, r3, r4])

    @staticmethod
    def list_ports():
        if serial is None:
            return []
        return [p.device for p in serial.tools.list_ports.comports()]


class RestValveClient(ValveClientBase):
    """Communicates with ESP32 via HTTP REST API (Wi-Fi)."""

    def __init__(self, base_url: str = "http://192.168.4.1", timeout: float = 2.0):
        self.base_url = base_url.rstrip("/")
        self.timeout = timeout

    def _request(self, endpoint: str, method: str = "GET", data: Optional[Dict] = None) -> Any:
        url = f"{self.base_url}{endpoint}"
        req_data = None
        headers = {}
        if data is not None:
            req_data = json.dumps(data).encode("utf-8")
            headers["Content-Type"] = "application/json"

        req = urllib.request.Request(url, data=req_data, headers=headers, method=method)
        try:
            with urllib.request.urlopen(req, timeout=self.timeout) as resp:
                raw = resp.read().decode("utf-8")
                return json.loads(raw)
        except Exception as e:
            return None

    def get_status(self) -> Dict[str, Any]:
        res = self._request("/api/status", method="GET")
        return res if res else {}

    def start_cycle(self) -> bool:
        res = self._request("/api/cycle/start", method="POST")
        return res is not None and res.get("status") == "ok"

    def pause_cycle(self) -> bool:
        res = self._request("/api/cycle/pause", method="POST")
        return res is not None and res.get("status") == "ok"

    def resume_cycle(self) -> bool:
        res = self._request("/api/cycle/resume", method="POST")
        return res is not None and res.get("status") == "ok"

    def stop_cycle(self) -> bool:
        res = self._request("/api/cycle/stop", method="POST")
        return res is not None and res.get("status") == "ok"

    def manual_open(self, channel: int) -> bool:
        res = self._request(f"/api/valve/open?channel={channel}", method="POST")
        return res is not None and res.get("status") == "ok"

    def close_all(self) -> bool:
        res = self._request("/api/valve/close", method="POST")
        return res is not None and res.get("status") == "ok"

    def update_config(self, flush_ch: int, active_mask: int,
                      flush_s: int, sample_s: int, rest_s: int, max_cycles: int) -> bool:
        payload = {
            "flush_channel": flush_ch,
            "active_mask": active_mask,
            "flush_s": flush_s,
            "sample_s": sample_s,
            "rest_s": rest_s,
            "max_cycles": max_cycles
        }
        res = self._request("/api/cycle/config", method="POST", data=payload)
        return res is not None and res.get("status") == "ok"

#!/usr/bin/env python3
"""
Growing Chamber Valve Controller - Command Line Interface (CLI)
Examples:
  python cli.py --port COM3 status
  python cli.py --port COM3 start
  python cli.py --port COM3 stop
  python cli.py --port COM3 valve 5
  python cli.py --url http://192.168.4.1 status
"""

import argparse
import sys
import json
from valve_client import SerialValveClient, RestValveClient, ValveClientBase


def get_client(args) -> ValveClientBase:
    if args.url:
        return RestValveClient(args.url)
    elif args.port:
        c = SerialValveClient(args.port, args.baud)
        if not c.connect():
            print(f"Error: Could not connect to serial port {args.port}")
            sys.exit(1)
        return c
    else:
        ports = SerialValveClient.list_ports()
        if ports:
            print(f"Auto-selecting detected port: {ports[0]}")
            c = SerialValveClient(ports[0], args.baud)
            if c.connect():
                return c
        print("Error: No connection specified. Provide --port <PORT> or --url <URL>.")
        sys.exit(1)


def main():
    parser = argparse.ArgumentParser(description="Growing Chamber Valve Controller CLI")
    parser.add_argument("--port", "-p", help="Serial port (e.g. COM3 or /dev/ttyUSB0)")
    parser.add_argument("--baud", "-b", type=int, default=115200, help="Serial baud rate (default: 115200)")
    parser.add_argument("--url", "-u", help="ESP32 Web URL (e.g. http://192.168.4.1)")

    subparsers = parser.add_subparsers(dest="command", required=True)

    # status
    subparsers.add_parser("status", help="Get current controller status")

    # start
    subparsers.add_parser("start", help="Start automated sampling cycle")

    # pause
    subparsers.add_parser("pause", help="Pause automated sampling cycle")

    # resume
    subparsers.add_parser("resume", help="Resume paused sampling cycle")

    # stop
    subparsers.add_parser("stop", help="Stop sampling cycle and close all valves")

    # valve
    valve_parser = subparsers.add_parser("valve", help="Manually control a valve channel")
    valve_parser.add_argument("channel", type=int, help="Valve channel 1..12 (0 to close all)")

    # config
    cfg_parser = subparsers.add_parser("config", help="Update sampling configuration")
    cfg_parser.add_argument("--flush-ch", type=int, default=5, help="Flush valve channel")
    cfg_parser.add_argument("--flush-s", type=int, default=60, help="Flush duration in seconds")
    cfg_parser.add_argument("--sample-s", type=int, default=180, help="Sample duration in seconds")
    cfg_parser.add_argument("--rest-s", type=int, default=0, help="Rest delay between rounds")
    cfg_parser.add_argument("--mask", type=int, default=4032, help="Active chambers bitmask")

    args = parser.parse_args()
    client = get_client(args)

    if args.command == "status":
        st = client.get_status()
        print(json.dumps(st, indent=2))
    elif args.command == "start":
        ok = client.start_cycle()
        print("Cycle started successfully." if ok else "Failed to start cycle.")
    elif args.command == "pause":
        ok = client.pause_cycle()
        print("Cycle paused." if ok else "Failed to pause cycle.")
    elif args.command == "resume":
        ok = client.resume_cycle()
        print("Cycle resumed." if ok else "Failed to resume cycle.")
    elif args.command == "stop":
        ok = client.stop_cycle()
        print("Cycle stopped. All valves closed." if ok else "Failed to stop cycle.")
    elif args.command == "valve":
        if args.channel == 0:
            ok = client.close_all()
            print("All valves closed." if ok else "Failed to close valves.")
        else:
            ok = client.manual_open(args.channel)
            print(f"Valve {args.channel} opened." if ok else f"Failed to open valve {args.channel}.")
    elif args.command == "config":
        ok = client.update_config(args.flush_ch, args.mask, args.flush_s, args.sample_s, args.rest_s, 0)
        print("Configuration updated." if ok else "Failed to update configuration.")


if __name__ == "__main__":
    main()

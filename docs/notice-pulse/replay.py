"""Replay the recorded countdown to an isolated game client on this machine."""
import argparse
from pathlib import Path
import socket
import time


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wrap", action="store_true", help="send a long notice first")
    args = parser.parse_args()
    event = Path(__file__).with_name("event.bin").read_bytes()
    if event[:4] != bytes((0xC1, len(event), 0x0D, 0)):
        raise ValueError("Unexpected recorded notice header")

    with socket.socket() as listener:
        listener.bind(("127.0.0.2", 46837))
        listener.listen(1)
        print("Waiting for the local test client on 127.0.0.2:46837", flush=True)
        connection, _ = listener.accept()
        with connection:
            time.sleep(1.5)
            if args.wrap:
                text = ("活动区域开放前请依次核对角色装备、背包容量和队伍成员。 "
                        "请在勇者大陆广场集合并等待队长发出出发通知。")
                packet = bytearray(event[:13]) + text.encode("utf-8") + bytes(4)
                packet[1] = len(packet)
                connection.sendall(packet)
            connection.sendall(event)
            print("Countdown sent. Keeping the connection open for observation.", flush=True)
            time.sleep(12)


if __name__ == "__main__":
    main()

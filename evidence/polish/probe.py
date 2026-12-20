#!/usr/bin/env python3
"""QEMU 验收探针：按时间节点截图 / 发送按键 / 输入内核参数。

用法: probe.py ISO legacy|uefi OUT PLAN.json
环境变量: QEMU_MEM（默认 2560MB）
"""
import json
import os
import shutil
import signal
import socket
import subprocess
import sys
import time
from PIL import Image

ISO, MODE, OUT, PLAN_JSON = sys.argv[1:5]
PLAN = json.loads(PLAN_JSON)
MEM = os.environ.get("QEMU_MEM", "2560")

os.makedirs(OUT, exist_ok=True)
mon = os.path.join(OUT, "mon.sock")
if os.path.exists(mon):
    os.unlink(mon)

cmd = ["qemu-system-x86_64", "-m", MEM, "-smp", "2",
       "-display", "none", "-vga", "std",
       "-cdrom", ISO, "-boot", "d",
       "-monitor", f"unix:{mon},server,nowait", "-no-reboot"]
if MODE == "uefi":
    vars_src = "/usr/share/OVMF/OVMF_VARS_4M.fd"
    vars_dst = os.path.join(OUT, "ovmf_vars.fd")
    shutil.copy(vars_src, vars_dst)
    cmd += ["-machine", "q35",
            "-drive", "if=pflash,format=raw,readonly=on,file=/usr/share/OVMF/OVMF_CODE_4M.fd",
            "-drive", f"if=pflash,format=raw,file={vars_dst}"]
else:
    cmd += ["-machine", "pc"]

p = subprocess.Popen(cmd, stdout=open(os.path.join(OUT, "qemu.log"), "w"),
                     stderr=subprocess.STDOUT, start_new_session=True)


def mon_cmd(c):
    s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    for _ in range(100):
        try:
            s.connect(mon)
            break
        except OSError:
            time.sleep(0.2)
    else:
        raise SystemExit("monitor socket 未就绪")
    s.settimeout(1.0)
    try:
        s.recv(4096)
    except Exception:
        pass
    s.sendall((c + "\n").encode())
    time.sleep(0.15)
    try:
        s.recv(4096)
    except Exception:
        pass
    s.close()


KEYMAP = {" ": "spc", "=": "equal", ".": "dot", "-": "minus", "/": "slash"}


def type_text(text, gap=0.05):
    for ch in text:
        mon_cmd("sendkey " + KEYMAP.get(ch, ch))
        time.sleep(gap)


def dump(name):
    ppm = os.path.join(OUT, name + ".ppm")
    png = os.path.join(OUT, name + ".png")
    mon_cmd(f"screendump {ppm}")
    for _ in range(20):
        if os.path.exists(ppm) and os.path.getsize(ppm) > 0:
            break
        time.sleep(0.1)
    if os.path.exists(ppm):
        Image.open(ppm).convert("RGB").save(png)
        os.unlink(ppm)
        print(f"[shot] {png}", flush=True)


t0 = time.time()
try:
    for step in PLAN:
        at = float(step.get("at", 0))
        wait = at - (time.time() - t0)
        if wait > 0:
            time.sleep(wait)
        if "key" in step:
            for k in step["key"].split():
                mon_cmd("sendkey " + k)
                time.sleep(float(step.get("gap", 0.4)))
            print(f"[key] {step['key']} @ {time.time()-t0:.1f}s", flush=True)
        if "type" in step:
            type_text(step["type"], float(step.get("char_gap", 0.05)))
            print(f"[type] {step['type']} @ {time.time()-t0:.1f}s", flush=True)
        if "shot" in step:
            dump(step["shot"])
finally:
    try:
        mon_cmd("quit")
    except Exception:
        pass
    time.sleep(1)
    if p.poll() is None:
        try:
            os.killpg(os.getpgid(p.pid), signal.SIGTERM)
        except Exception:
            p.kill()
    print("done", flush=True)

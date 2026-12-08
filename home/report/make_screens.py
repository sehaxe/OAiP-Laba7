#!/usr/bin/env python3
"""Прогоняет бинарники ЛБ7 и складывает реальный вывод в assets/term.json."""
import json
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ASSETS = ROOT / "report" / "assets"
TITLE = "sehaxe@cachyos: ~/OAiP-Laba7/home"

STRING = "Строка: "
K = "k (1..100): "
S = "Строка S: "
S0 = "Строка S0: "
C = "Символ C: "
COUNT = "Количество строк n (1..20): "


def strings_prompts(n: int) -> list[str]:
    return [COUNT] + [f"Строка {i}: " for i in range(1, n + 1)]


SESSIONS = {
    1: [
        ([STRING, K], ["one two three", "2"]),
        ([STRING, K], ["a b", "1"]),
    ],
    2: [
        ([S, S0, C], ["abcabc", "X", "a"]),
        ([S, S0, C], ["hi", "!", "i"]),
    ],
    3: [
        (strings_prompts(3), ["3", "aa bb", "hello", "cat"]),
        (strings_prompts(2), ["2", "x", "long word"]),
    ],
}

EXPECTED = {
    (1, 0): "Результат: one three",
    (1, 1): "Результат: b",
    (2, 0): "Результат: aXbcaXbc",
    (2, 1): "Результат: hi!",
    (3, 0): "hello\ncat\naa bb",
    (3, 1): "long word\nx",
}


def screen_lines(prompts: list[str], user_input: str, out: str) -> list[dict]:
    inputs = user_input.split("\n") if user_input else []
    if len(inputs) != len(prompts):
        raise RuntimeError(f"вводов {len(inputs)}, приглашений {len(prompts)}")
    lines: list[dict] = []
    pos = 0
    for prompt, answer in zip(prompts, inputs):
        idx = out.find(prompt, pos)
        if idx < 0:
            raise RuntimeError(f"приглашение не найдено: {prompt!r}")
        for text in out[pos:idx].splitlines():
            if text:
                lines.append({"out": text})
        lines.append({"echo": {"prompt": prompt, "input": answer}})
        pos = idx + len(prompt)
    for text in out[pos:].splitlines():
        if text:
            lines.append({"out": text})
    return lines


def run_task(n: int, runs: list[tuple[list[str], list[str]]]) -> list[dict]:
    session = []
    for k, (run_prompts, inputs) in enumerate(runs):
        user_input = "\n".join(inputs)
        proc = subprocess.run(
            [f"./{n}/main"],
            input=user_input + "\n",
            capture_output=True,
            text=True,
            cwd=ROOT,
        )
        if proc.returncode != 0:
            raise RuntimeError(f"task {n}: код возврата {proc.returncode}")
        want = EXPECTED[(n, k)]
        if want not in proc.stdout:
            raise RuntimeError(f"task {n}, запуск {k}: нет {want!r}")
        session.append({
            "cmd": f"./{n}/main",
            "lines": screen_lines(run_prompts, user_input, proc.stdout),
        })
    return session


if __name__ == "__main__":
    ASSETS.mkdir(parents=True, exist_ok=True)
    data = {}
    for n, runs in SESSIONS.items():
        data[str(n)] = {
            "title": TITLE,
            "dir": "~/OAiP-Laba7/home",
            "runs": run_task(n, runs),
        }
        print(f"ok: задача {n} ({len(runs)} запуска)")
    out = ASSETS / "term.json"
    out.write_text(json.dumps(data, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"ok: {out.relative_to(ROOT)}")

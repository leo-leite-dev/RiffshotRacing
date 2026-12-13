"""Verifica o código do processo e o appLog de uma única execução de QA."""

import argparse
from pathlib import Path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("codigo_saida", type=int)
    parser.add_argument("resolucao", choices=("1280x720", "1920x1080"))
    args = parser.parse_args()
    lines = args.log.read_bytes().splitlines()
    resolution = b"res " + args.resolucao.replace("x", " ").encode("ascii")
    errors = []
    if args.codigo_saida != 0:
        errors.append(f"processo encerrou com 0x{args.codigo_saida & 0xffffffff:08X}")
    if lines.count(b"Terminate...") != 1:
        errors.append("esperado um único encerramento no log")
    elif resolution not in lines[:lines.index(b"Terminate...")]:
        errors.append("resolução esperada ausente antes do encerramento")
    if lines[-1:] != [b"Exit"] or lines.count(b"Exit") != 1:
        errors.append("marcador final Exit ausente ou ambíguo")
    if any(line.startswith((b"stdError:", b"undefError")) for line in lines):
        errors.append("o jogo registrou uma exceção")
    if errors:
        parser.exit(1, "; ".join(errors) + "\n")
    print("Código e log compatíveis com saída normal.")


if __name__ == "__main__":
    main()

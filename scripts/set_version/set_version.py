"""Simple version changer for platformio.ini file

platformio.ini structure:
[common]
version = {VERSION}"""
import re, os
from pathlib import Path

VERSION_PATTERN = re.compile(
                             r"(^\[common\][^\[]*?^version\s*=\s*)([^\r\n]*)",
                             flags=re.MULTILINE | re.DOTALL,
                            )

def set_version(version: str, root_path: str = os.curdir, ini_path: str = "platformio.ini", encoding: str = "utf-8"):
    path = Path(root_path, ini_path)
    text = path.read_text(encoding=encoding)

    text, count = VERSION_PATTERN.subn(rf"\g<1>{version}", text) # Change version

    if count == 0:
        print(f'{__file__}: E: not found section [common] or "version" var inside')
        raise RuntimeError(f"Version definition not found in {str(path)}")

    if count > 1:
        print(f"{__file__}: W: version definitions more than one")

    path.write_text(text, encoding=encoding)


if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser(description="Simple version changer for platformio.ini file")

    parser.add_argument("-r", "--root", type=str, required=False, default=os.getcwd(),
                        help="path to project root. DEFAULT: current working directory")
    parser.add_argument("-i", "--ini", type=str, required=False, default="platformio.ini",
                        help="path to PlatformIO configuration file from ROOT. DEFAULT: platformio.ini")
    parser.add_argument("-e", "--encoding", type=str, required=False, default="utf-8",
                        help="PlatoformIO configuration file encoding. DEFAULT: utf-8")
    parser.add_argument("VERSION", type=str,
                        help="new version")

    args = parser.parse_args()

    set_version(args.VERSION, args.root, args.ini, args.encoding.lower())

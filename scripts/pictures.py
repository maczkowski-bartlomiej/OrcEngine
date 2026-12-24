# /// script
# requires-python = ">=3.11"
# dependencies = ["pillow>=11"]
# ///
"""Compares the pictures of the last smoke run with the Reference Pictures, and lets the human approve one.

    uv run --no-project scripts/pictures.py compare [preset]
    uv run --no-project scripts/pictures.py approve <layer> [preset]

Only the human runs `approve`: an agent could otherwise hide its own bug.
"""

import argparse
import shutil
import sys
from pathlib import Path

from PIL import Image, ImageChops

sys.dont_write_bytecode = True  # Git does not ignore scripts/__pycache__
import demo

# The same names as PICTURE_LAYERS in TestProject/source/DemoUtilities.cpp.
LAYERS = ("CameraTest", "CirclesTest", "InputTest", "RectanglesTest", "SpritesTest", "ScriptTest")
REFERENCES = demo.ROOT / "TestProject/reference"

# A pixel differs when a channel is off by more than CHANNEL_TOLERANCE of 255; a picture fails when more than
# PIXEL_TOLERANCE pixels differ. The limit is tight because a loose one hides a broken letter in a small label.
CHANNEL_TOLERANCE = 8
PIXEL_TOLERANCE = 48


def new_pictures(preset: str = demo.DEFAULT_PRESET) -> Path:
    return demo.folder(preset) / "pictures"


def shown(path: Path) -> str:
    return (path.relative_to(demo.ROOT) if path.is_relative_to(demo.ROOT) else path).as_posix()


def compare(pictures: Path, references: Path, compared: bool = demo.WINDOWS) -> list[str]:
    """Returns `error: ` and `note: ` lines; none when every picture equals its Reference Picture."""
    differences = pictures / "differences"
    if differences.exists():
        shutil.rmtree(differences)

    saved = {file.stem for file in pictures.glob("*.png") if file.is_file()}
    lines = [f"error: {layer}: the run saved no picture" for layer in LAYERS if layer not in saved]
    lines += [
        f"error: {layer}: the run saved a picture, but LAYERS in scripts/pictures.py does not name it"
        for layer in sorted(saved.difference(LAYERS))
    ]
    if not compared:
        lines.append(
            "note: pictures not compared: the Reference Pictures were made on Windows. "
            f"New pictures: {shown(pictures)}"
        )
        return lines

    for layer in LAYERS:
        if layer in saved:
            name = f"{layer}.png"
            lines += compare_layer(layer, pictures / name, references / name, differences / name)
    return lines


def compare_layer(layer: str, new: Path, reference: Path, difference: Path) -> list[str]:
    if not reference.is_file():
        return [
            f"note: {layer}: not approved yet. New picture: {shown(new)}. "
            f"The human approves it with: uv run --no-project scripts/pictures.py approve {layer}"
        ]

    with Image.open(new) as new_file, Image.open(reference) as reference_file:
        new_image, reference_image = new_file.convert("RGB"), reference_file.convert("RGB")
    paths = [f"error:   reference: {shown(reference)}", f"error:   new: {shown(new)}"]
    if new_image.size != reference_image.size:
        new_size, reference_size = ("{}x{}".format(*image.size) for image in (new_image, reference_image))
        return [f"error: {layer}: the new picture is {new_size}, the Reference Picture {reference_size}", *paths]

    # White where the largest difference of the three channels is over the tolerance, black elsewhere.
    red, green, blue = ImageChops.difference(new_image, reference_image).split()
    largest = ImageChops.lighter(ImageChops.lighter(red, green), blue)
    differing = largest.point(lambda value: 255 if value > CHANNEL_TOLERANCE else 0)
    count = differing.histogram()[255]
    if count <= PIXEL_TOLERANCE:
        return []

    picture = reference_image.convert("L").point(lambda value: value // 3).convert("RGB")
    picture.paste((255, 0, 0), mask=differing)
    difference.parent.mkdir(exist_ok=True)
    picture.save(difference)
    return [
        f"error: {layer}: {count} pixels differ from the Reference Picture, {PIXEL_TOLERANCE} are allowed",
        *paths,
        f"error:   difference: {shown(difference)}",
    ]


def approve(layer: str, pictures: Path, references: Path) -> list[str]:
    """Makes the new picture the Reference Picture, after the human typed the name of the layer in a terminal."""
    if not (sys.stdin.isatty() and sys.stdout.isatty()):
        return ["error: only the human approves pictures, in a terminal"]
    if layer not in LAYERS:
        return [f"error: {layer} is not one of the layers with a picture: {', '.join(LAYERS)}"]
    new, reference = pictures / f"{layer}.png", references / f"{layer}.png"
    if not new.is_file():
        return [f"error: {layer}: no new picture at {shown(new)}; run the Smoke Test first"]

    print(f"New picture: {shown(new)}")
    if input("Look at it. To approve it, type the name of the layer: ") != layer:
        return [f"error: {layer}: not approved, the answer was not the name of the layer"]
    shutil.copyfile(new, reference)
    return [f"{layer}: approved. Commit {shown(reference)}"]


def main() -> int:
    parser = argparse.ArgumentParser(description="Compares and approves the pictures of the Smoke Test.")
    commands = parser.add_subparsers(dest="command", required=True)
    compare_command = commands.add_parser("compare", help="compare the new pictures with the Reference Pictures")
    approve_command = commands.add_parser("approve", help="only for the human: approve the new picture of a layer")
    approve_command.add_argument("layer")
    for command in (compare_command, approve_command):
        command.add_argument("preset", nargs="?", default=demo.DEFAULT_PRESET)
    arguments = parser.parse_args()

    pictures = new_pictures(arguments.preset)
    if arguments.command == "compare":
        lines = compare(pictures, REFERENCES)
    else:
        lines = approve(arguments.layer, pictures, REFERENCES)
    for line in lines:
        print(line)
    return 1 if any(line.startswith("error: ") for line in lines) else 0


if __name__ == "__main__":
    sys.exit(main())

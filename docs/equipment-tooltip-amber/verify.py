from pathlib import Path

from PIL import Image, ImageChops

DIRECTORY = Path(__file__).resolve().parent
GREEN = (25, 255, 127)
WHITE = (255, 255, 255)
GOLD = (255, 204, 25)
PURPLE = (255, 25, 255)

# The crop starts below the top border and ends within the first purple line.
SAMPLES = [
    ("800x600", "before", (371, 154, 545, 190), (0, 1)),
    ("800x600", "after", (371, 143, 545, 190), (5, 6)),
    ("1600x900", "before", (1006, 323, 1232, 369), (3, 3)),
    ("1600x900", "after", (1006, 309, 1232, 366), (8, 9)),
]


def rows_of(image, color):
    return [
        y for y in range(image.height)
        if any(image.getpixel((x, y)) == color for x in range(image.width))
    ]


def verify_spacing(size, stage, bounds, expected):
    with Image.open(DIRECTORY / f"{size}-{stage}.png") as frame:
        crop = frame.convert("RGB").crop(bounds)
    title = rows_of(crop, GREEN)
    team = rows_of(crop, WHITE if stage == "before" else GOLD)
    property_rows = rows_of(crop, PURPLE)
    gaps = ((title[-1] + 1, team[0]), (team[-1] + 1, property_rows[0]))
    measured = tuple(end - start for start, end in gaps)
    assert measured == expected, (size, stage, measured)
    for start, end in gaps:
        if start < end:
            assert crop.crop((0, start, crop.width, end)).getbbox() is None
    print(f"{size} {stage}: {measured[0]} / {measured[1]} px")


def verify_border(size):
    with Image.open(DIRECTORY / f"{size}-border.png") as animation:
        width, height = animation.size
        inner = (5, 5, width - 5, height - 5)
        first = animation.convert("RGB")
        assert animation.n_frames > 1
        changed = False
        for index in range(1, animation.n_frames):
            animation.seek(index)
            delta = ImageChops.difference(animation.convert("RGB"), first)
            assert delta.crop(inner).getbbox() is None
            changed |= delta.getbbox() is not None
        assert changed
        print(f"{size}: {animation.n_frames} frames, zero changed interior pixels")


if __name__ == "__main__":
    for sample in SAMPLES:
        verify_spacing(*sample)
    for resolution in ("800x600", "1600x900"):
        verify_border(resolution)

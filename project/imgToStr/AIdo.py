from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

FONT_PATH = r"C:\Windows\Fonts\arial.ttf"
OUT_DIR = Path("arial_glyphs")
FONT_SIZE = 64
CANVAS_SIZE = 96


def sanitize_filename(ch: str) -> str:
    # Windows 파일명 금지 문자 및 대소문자 구분 충돌 방지
    if ch == " ":
        return "space"
    return f"{ord(ch):03d}_{ch}" if ch in r'\/:*?"<>|' or ch.isalpha() else f"{ord(ch):03d}"


def export_arial_glyphs(font_path: str = FONT_PATH, out_dir: Path = OUT_DIR, font_size: int = FONT_SIZE) -> None:
    out_dir.mkdir(parents=True, exist_ok=True)
    font = ImageFont.truetype(font_path, font_size)

    chars = [" "] + [chr(c) for c in range(33, 127)]
    for ch in chars:
        # 흰 배경("L" = 255), 검정 글자(0)
        img = Image.new("L", (CANVAS_SIZE, CANVAS_SIZE), 255)
        draw = ImageDraw.Draw(img)

        bbox = draw.textbbox((0, 0), ch, font=font)
        text_w = bbox[2] - bbox[0]
        text_h = bbox[3] - bbox[1]

        # 캔버스 중앙 배치(상하/좌우 오프셋 보정)
        x = (CANVAS_SIZE - text_w) // 2 - bbox[0]
        y = (CANVAS_SIZE - text_h) // 2 - bbox[1]
        draw.text((x, y), ch, fill=0, font=font)

        filename = f"{sanitize_filename(ch)}.png"
        img.save(out_dir / filename)

    print(f"총 {len(chars)}개 이미지 저장 완료 -> {out_dir.resolve()}")


if __name__ == "__main__":
    export_arial_glyphs()
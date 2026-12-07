#아스키(ASCII, 0~127, 7비트) 전체가 아니라 출력 가능한 문자(Printable ASCII) 95자만 뽑고 있습니다.
#현재 코드에서 뽑는 범위: 공백(32, ' ') + 33(!)부터 126(~)까지, 개수: 총 95개
#제외된 아스키 코드(0~31, 127): NUL(0), TAB(9), LF(10, 줄바꿈), CR(13), DEL(127) 같은 제어 문자(Control Characters)는 화면에 글자 모양으로 그려지는 문자가 아니므로 제외했습니다. (만약 0~127을 전부 넣으면 제어 문자에 대해서도 빈 이미지나 대체 글리프가 생깁니다.)

#뽑아낸 이미지는 96x96픽셀


from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

FONT_PATH = r"C:\Windows\Fonts\arial.ttf"
OUT_DIR = Path("arial_glyphs")
FONT_SIZE = 64
CANVAS_SIZE = 96


def sanitize_filename(ch: str) -> str:
    if ch == " ":
        return "space"
    if ch.isalnum():
        return f"{ord(ch):03d}_{ch}"
    return f"{ord(ch):03d}"


def export_arial_glyphs(
    font_path: str = FONT_PATH,
    out_dir: Path = OUT_DIR,
    font_size: int = FONT_SIZE,
) -> None:
    out_dir.mkdir(parents=True, exist_ok=True)
    font = ImageFont.truetype(font_path, font_size)

    chars = [" "] + [chr(c) for c in range(33, 127)]
    for ch in chars:
        img = Image.new("L", (CANVAS_SIZE, CANVAS_SIZE), 255)
        draw = ImageDraw.Draw(img)

        bbox = draw.textbbox((0, 0), ch, font=font)
        text_w = bbox[2] - bbox[0]
        text_h = bbox[3] - bbox[1]

        x = (CANVAS_SIZE - text_w) // 2 - bbox[0]
        y = (CANVAS_SIZE - text_h) // 2 - bbox[1]
        draw.text((x, y), ch, fill=0, font=font)

        filename = f"{sanitize_filename(ch)}.png"
        img.save(out_dir / filename)

    print(f"총 {len(chars)}개 이미지 저장 완료 -> {out_dir.resolve()}")


if __name__ == "__main__":
    export_arial_glyphs()
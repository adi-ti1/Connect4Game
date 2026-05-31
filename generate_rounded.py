import sys
from PIL import Image, ImageDraw

def create_rounded_rect(width, height, radius, output_path):
    # Create an image with transparent background, scaling up for anti-aliasing
    scale = 4
    w = width * scale
    h = height * scale
    r = radius * scale
    
    img = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)
    
    # Draw rounded rectangle (pure white)
    draw.rounded_rectangle((0, 0, w, h), r, fill=(255, 255, 255, 255))
    
    # Downsample for perfect anti-aliasing
    img = img.resize((width, height), Image.Resampling.LANCZOS)
    img.save(output_path, "PNG")
    print(f"Saved {output_path}")

if __name__ == "__main__":
    create_rounded_rect(200, 200, 40, "Content/images/bg_rounded.png")

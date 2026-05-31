import sys
from PIL import Image

def make_magenta_transparent(input_path, output_path, tolerance=60):
    img = Image.open(input_path)
    img = img.convert("RGBA")
    
    datas = img.getdata()
    newData = []
    
    # Target magenta is (255, 0, 255)
    for item in datas:
        # Check if the color is close to magenta
        r, g, b, a = item
        if r > 255 - tolerance and g < tolerance and b > 255 - tolerance:
            # Fully transparent
            newData.append((255, 255, 255, 0))
        elif r > 200 and g < 100 and b > 200:
            # Semi-transparent for anti-aliasing edge softening
            alpha = int((g / 100.0) * 255)
            newData.append((r, g, b, alpha))
        else:
            newData.append(item)
            
    img.putdata(newData)
    
    # Crop to bounding box to remove extra transparent space
    bbox = img.getbbox()
    if bbox:
        img = img.crop(bbox)
        
    img.save(output_path, "PNG")
    print(f"Saved transparent image to {output_path}")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python process_image.py <input> <output>")
        sys.exit(1)
        
    make_magenta_transparent(sys.argv[1], sys.argv[2])

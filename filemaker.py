import random
import struct

LETTERS = "ABEKMHOPCTYX"
BRANDS = ["Toyota", "BMW", "Audi", "Lada", "Ford", "Kia", "Mazda", "Honda", "Volvo", "Skoda"]
OWNERS = ["Иванов И.И.", "Петров П.П.", "Сидоров С.С.", "Смирнов А.В.", "Кузнецов Д.Н.", "Попов Е.М.", "Васильев К.Р.", "Соколов М.А."]
CITIES = ["Москва", "Самара", "Казань", "Тула", "Пермь", "Омск", "Томск", "Сочи"]

def make_plate():
    c1 = random.choice(LETTERS)
    digits = random.randint(100, 999)
    c2 = random.choice(LETTERS)
    c3 = random.choice(LETTERS)
    region = random.randint(10, 99)
    return f"{c1}{digits}{c2}{c3}{region}"

def generate_datasets(volumes):
    for total in volumes:
        txt_path = f"cars_{total}.txt"
        bin_path = f"cars_{total}.bin"
        unique_plates = set()

        with open(txt_path, "w", encoding="utf-8") as tf:
            for _ in range(total):
                while True:
                    plate = make_plate()
                    if plate not in unique_plates:
                        unique_plates.add(plate)
                        break
                brand = random.choice(BRANDS)
                owner = f"{random.choice(OWNERS)}, {random.choice(CITIES)}"
                tf.write(f"{plate}|{brand}|{owner}\n")

        with open(txt_path, "r", encoding="utf-8") as tf, open(bin_path, "wb") as bf:
            for line in tf:
                fields = line.strip().split("|")
                if len(fields) == 3:
                    p_bytes = fields[0].encode("utf-8")[:15]
                    b_bytes = fields[1].encode("utf-8")[:31]
                    o_bytes = fields[2].encode("utf-8")[:79]
                    bf.write(struct.pack("16s32s80s", p_bytes, b_bytes, o_bytes))

if __name__ == "__main__":
    generate_datasets([100, 1000, 10000])
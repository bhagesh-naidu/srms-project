#!/usr/bin/env python3
"""
Script to add new 100 student records to SRMS database
Data format: Roll,Name,Maths,Physics,Chemistry
"""

import struct

def calculate_grade(percentage):
    """Calculate grade based on percentage"""
    if percentage >= 90:
        return 'A'
    elif percentage >= 80:
        return 'B'
    elif percentage >= 70:
        return 'C'
    elif percentage >= 60:
        return 'D'
    elif percentage >= 50:
        return 'E'
    else:
        return 'F'

def pack_student(roll, name, maths, physics, chemistry):
    """Pack student data into binary format matching C struct"""
    marks = [maths, physics, chemistry]
    total = sum(marks)
    percentage = total / 3.0
    grade = calculate_grade(percentage)
    
    # Ensure name is exactly 50 bytes (including null terminator)
    name_bytes = name.encode('utf-8')[:49]  # max 49 chars
    name_padded = name_bytes + b'\x00' * (50 - len(name_bytes))
    
    # Pack struct exactly as C does with pragma pack(1):
    # int (4) + char[50] (50) + float[3] (12) + float (4) + float (4) + char (1) = 75 bytes total
    packed = struct.pack('i', roll)  # roll (int, 4 bytes)
    packed += name_padded  # name (50 bytes, includes null terminator)
    packed += struct.pack('fff', marks[0], marks[1], marks[2])  # 3 floats (12 bytes)
    packed += struct.pack('f', total)  # total (4 bytes)
    packed += struct.pack('f', percentage)  # percentage (4 bytes)
    packed += grade.encode('ascii')  # grade (1 byte)
    
    # Verify size is exactly 75 bytes
    assert len(packed) == 75, f"Packed size is {len(packed)}, expected 75"
    
    return packed, percentage, grade

# Student data - 100 students
students_data = [
    (1, "SaiTeja", 85, 78, 92), (2, "SaiCharan", 85, 78, 92), (3, "SaiKiran", 85, 78, 92), (4, "SaiPrasad", 85, 78, 92), (5, "SaiKrishna", 85, 78, 92),
    (6, "SaiKumar", 85, 78, 92), (7, "SaiPriya", 85, 78, 92), (8, "SaiDeepika", 85, 78, 92), (9, "SaiKalyan", 85, 78, 92), (10, "SaiChaitanya", 85, 78, 92),
    (11, "SriTeja", 76, 81, 69), (12, "SriCharan", 76, 81, 69), (13, "SriKiran", 76, 81, 69), (14, "SriPrasad", 76, 81, 69), (15, "SriKrishna", 76, 81, 69),
    (16, "SriKumar", 76, 81, 69), (17, "SriPriya", 76, 81, 69), (18, "SriDeepika", 76, 81, 69), (19, "SriKalyan", 76, 81, 69), (20, "SriChaitanya", 76, 81, 69),
    (21, "VenkataTeja", 90, 88, 91), (22, "VenkataCharan", 90, 88, 91), (23, "VenkataKiran", 90, 88, 91), (24, "VenkataPrasad", 90, 88, 91), (25, "VenkataKrishna", 90, 88, 91),
    (26, "VenkataKumar", 90, 88, 91), (27, "VenkataPriya", 90, 88, 91), (28, "VenkataDeepika", 90, 88, 91), (29, "VenkataKalyan", 90, 88, 91), (30, "VenkataChaitanya", 90, 88, 91),
    (31, "NagaTeja", 64, 72, 70), (32, "NagaCharan", 64, 72, 70), (33, "NagaKiran", 64, 72, 70), (34, "NagaPrasad", 64, 72, 70), (35, "NagaKrishna", 64, 72, 70),
    (36, "NagaKumar", 64, 72, 70), (37, "NagaPriya", 64, 72, 70), (38, "NagaDeepika", 64, 72, 70), (39, "NagaKalyan", 64, 72, 70), (40, "NagaChaitanya", 64, 72, 70),
    (41, "LakshmiTeja", 55, 60, 58), (42, "LakshmiCharan", 55, 60, 58), (43, "LakshmiKiran", 55, 60, 58), (44, "LakshmiPrasad", 55, 60, 58), (45, "LakshmiKrishna", 55, 60, 58),
    (46, "LakshmiKumar", 55, 60, 58), (47, "LakshmiPriya", 55, 60, 58), (48, "LakshmiDeepika", 55, 60, 58), (49, "LakshmiKalyan", 55, 60, 58), (50, "LakshmiChaitanya", 55, 60, 58),
    (51, "HariTeja", 95, 96, 92), (52, "HariCharan", 95, 96, 92), (53, "HariKiran", 95, 96, 92), (54, "HariPrasad", 95, 96, 92), (55, "HariKrishna", 95, 96, 92),
    (56, "HariKumar", 95, 96, 92), (57, "HariPriya", 95, 96, 92), (58, "HariDeepika", 95, 96, 92), (59, "HariKalyan", 95, 96, 92), (60, "HariChaitanya", 95, 96, 92),
    (61, "ChandraTeja", 82, 79, 85), (62, "ChandraCharan", 82, 79, 85), (63, "ChandraKiran", 82, 79, 85), (64, "ChandraPrasad", 82, 79, 85), (65, "ChandraKrishna", 82, 79, 85),
    (66, "ChandraKumar", 82, 79, 85), (67, "ChandraPriya", 82, 79, 85), (68, "ChandraDeepika", 82, 79, 85), (69, "ChandraKalyan", 82, 79, 85), (70, "ChandraChaitanya", 82, 79, 85),
    (71, "RamaTeja", 73, 68, 74), (72, "RamaCharan", 73, 68, 74), (73, "RamaKiran", 73, 68, 74), (74, "RamaPrasad", 73, 68, 74), (75, "RamaKrishna", 73, 68, 74),
    (76, "RamaKumar", 73, 68, 74), (77, "RamaPriya", 73, 68, 74), (78, "RamaDeepika", 73, 68, 74), (79, "RamaKalyan", 73, 68, 74), (80, "RamaChaitanya", 73, 68, 74),
    (81, "GouriTeja", 67, 71, 69), (82, "GouriCharan", 67, 71, 69), (83, "GouriKiran", 67, 71, 69), (84, "GouriPrasad", 67, 71, 69), (85, "GouriKrishna", 67, 71, 69),
    (86, "GouriKumar", 67, 71, 69), (87, "GouriPriya", 67, 71, 69), (88, "GouriDeepika", 67, 71, 69), (89, "GouriKalyan", 67, 71, 69), (90, "GouriChaitanya", 67, 71, 69),
    (91, "BhanuTeja", 88, 84, 90), (92, "BhanuCharan", 88, 84, 90), (93, "BhanuKiran", 88, 84, 90), (94, "BhanuPrasad", 88, 84, 90), (95, "BhanuKrishna", 88, 84, 90),
    (96, "BhanuKumar", 88, 84, 90), (97, "BhanuPriya", 88, 84, 90), (98, "BhanuDeepika", 88, 84, 90), (99, "BhanuKalyan", 88, 84, 90), (100, "BhanuChaitanya", 88, 84, 90),
]

# Write to student.dat file
output_file = r"C:\codes\srms ccc project\student.dat"

print("=" * 90)
print("ADDING 100 NEW STUDENT RECORDS TO DATABASE")
print("=" * 90)

with open(output_file, 'wb') as f:
    for roll, name, maths, physics, chemistry in students_data:
        packed, percentage, grade = pack_student(roll, name, maths, physics, chemistry)
        f.write(packed)
        print(f"[OK] Roll {roll:3d} | {name:18s} | Maths: {maths:5.1f} | Physics: {physics:5.1f} | Chemistry: {chemistry:5.1f} | {percentage:6.2f}% | {grade}")

print("=" * 90)
print(f"[OK] Successfully added {len(students_data)} students to database!")
print(f"[OK] Database file: {output_file}")
print("=" * 90)


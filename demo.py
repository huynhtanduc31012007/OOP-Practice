import sympy

def tim_diem_dung(chuoi_ham_so):
    print(f"Hàm số đầu vào: f = {chuoi_ham_so}")
    print("-" * 40) # Chổ ni in ra 40 dấu - "-------...-----"
    
    # Bước 1: Chuyển chuỗi văn bản thành biểu thức toán học
    # Tức là chuyển xâu hàm số thành biểu thức toán học để máy tính hiểu 
    f = sympy.sympify(chuoi_ham_so)
    
    # Bước 2: Tìm các biến số có trong hàm số
    # Ví dụ f = "x^2 + y^3 + z" thì nó sẽ trích ra đc các biến x y z
    tap_hop_bien = f.free_symbols
    danh_sach_bien = list(tap_hop_bien) # Nó lưu các biến ở đây
    
    # Sắp xếp các biến theo thứ tự bảng chữ cái (x, y, z...) cho dễ nhìn
    # Dùng hàm str để chuyển biến toán học thành chữ cái khi sắp xếp
    danh_sach_bien = sorted(danh_sach_bien, key=str) 
    
    # Kiểm tra nếu hàm số là hằng số (không có biến)
    if len(danh_sach_bien) == 0:
        print("Lỗi: Hàm số không chứa biến số nào!")
        return
        
    # Tạo một chuỗi chứa tên các biến để in ra màn hình (ví dụ: "x, y, z")
    danh_sach_ten_bien = []
    for bien in danh_sach_bien:
        danh_sach_ten_bien.append(str(bien))
    
    # 2 lệnh bên dưới là in ra các biến trích được, bủm ko cần quan tâm lắm
    chuoi_ten_bien = ", ".join(danh_sach_ten_bien)
    print(f"Hàm số có {len(danh_sach_bien)} biến. Các biến nhận diện được: ({chuoi_ten_bien})")
    
    # Bước 3: Tính đạo hàm riêng cho từng biến và lưu vào một danh sách
    # Lấy từng biến trong danh sách biến ra để tính đạo hàm riêng theo biến đó á e
    # Với mỗi lần đạo hàm thì mình có được một phương trình, mình thêm nó vào he_phuong_trinh
    he_phuong_trinh = []
    for bien in danh_sach_bien:
        dao_ham = sympy.diff(f, bien)
        he_phuong_trinh.append(dao_ham)
        print(f"Đạo hàm f'_{bien} = {dao_ham}")
        
    # Bước 4: Giải hệ phương trình (khi cho tất cả đạo hàm = 0)
    diem_dung = sympy.solve(he_phuong_trinh, danh_sach_bien, dict=True)
    
    # Bước 5: Hiển thị kết quả tọa độ điểm dừng
    print("-" * 40)
    print("KẾT QUẢ TÌM ĐIỂM DỪNG:")
    if len(diem_dung) == 0:
        print("Không tìm thấy điểm dừng nào.")
    else:
        for diem in diem_dung:
            # Tạo một danh sách chứa giá trị tọa độ của điểm này
            danh_sach_toa_do = []
            
            for bien in danh_sach_bien:
                # Kiểm tra xem biến này có kết quả cụ thể hay không
                if bien in diem:
                    gia_tri = str(diem[bien])
                else:
                    # Nếu biến không có kết quả cụ thể (biến tự do), ta giữ nguyên tên biến
                    gia_tri = str(bien)
                    
                danh_sach_toa_do.append(gia_tri)
            
            # Ghép các giá trị lại thành chuỗi (ví dụ: "0, 0, 0")
            chuoi_toa_do = ", ".join(danh_sach_toa_do)
            
            # In ra màn hình định dạng: (x, y, z) = (a, b, c) là điểm dừng.
            print(f"({chuoi_ten_bien}) = ({chuoi_toa_do}) là điểm dừng.")

# ==========================================
# CHẠY THỬ NGHIỆM CODE
# ==========================================

# Ví dụ 1: Hàm 2 biến (Sử dụng lại ví dụ toán học ở mục 1.2)
print("VÍ DỤ 1: HÀM 2 BIẾN")
ham_2_bien = 'x**3 + y**3 - 3*x*y'
tim_diem_dung(ham_2_bien)

print("\n" + "="*50 + "\n")

# Ví dụ 2: Hàm 3 biến
print("VÍ DỤ 2: HÀM 3 BIẾN")
ham_3_bien = 'x**2 + 2*y**2 + 3*z**2 - 2*x*y - 4*z'
tim_diem_dung(ham_3_bien)
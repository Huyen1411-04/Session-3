# Báo Cáo Phân Tích File Thực Thi Nhị Phân (Binary Inspection Report)

- **File phân tích**: `Lab 4/memory_layout` (Định dạng ELF 64-bit)
- **Công cụ sử dụng**: `nm`, `readelf`, `ldd`, `objdump`

---

## 1. Công cụ `readelf` — Đọc Header và Cấu trúc file ELF
- **Lệnh thực hiện**: `readelf -h memory_layout`
- **Kết quả thu được**:
  - **Magic**: `7f 45 4c 46` (`.ELF` — Định dạng chuẩn của Linux).
  - **Class**: `ELF64` (Kiến trúc 64-bit).
  - **Type**: `DYN / PIE` (Position-Independent Executable — Hỗ trợ kỹ thuật bảo mật ASLR).
  - **Machine**: `Advanced Micro Devices X86-64`.
  - **Entry point address**: `0x12b0` (Địa chỉ hàm `_start` đầu tiên được CPU gọi).

---

## 2. Công cụ `nm` — Tra cứu Bảng ký hiệu (Symbol Table)
- **Lệnh thực hiện**: `nm memory_layout`
- **Kết quả phân loại ký hiệu**:
  - `T` *(Text)*: `dummy_function`, `main` ➔ Nằm trong vùng mã lệnh thực thi.
  - `D / d` *(Data)*: `global_initialized_var`, `static_initialized_var` ➔ Nằm trong vùng Data đã khởi tạo.
  - `B / b` *(BSS)*: `global_uninitialized_var`, `static_uninitialized_var` ➔ Nằm trong vùng BSS chưa khởi tạo.
  - `U` *(Undefined)*: `__libc_start_main`, `printf`, `malloc` ➔ Các hàm từ thư viện ngoài chưa nạp.

---

## 3. Công cụ `ldd` — Liệt kê Thư viện liên kết động (Dynamic Dependencies)
- **Lệnh thực hiện**: `ldd memory_layout`
- **Các thư viện phụ thuộc**:
  - `linux-vdso.so.1`: Thư viện ảo tăng tốc System Call của Linux Kernel.
  - `libc.so.6` (`/lib/x86_64-linux-gnu/libc.so.6`): Thư viện C chuẩn (C Standard Library - chứa `printf`, `malloc`, `free`...).
  - `/lib64/ld-linux-x86-64.so.2`: Trình nạp động (Dynamic Linker/Loader).

---

## 4. Công cụ `objdump` — Dịch ngược Mã máy sang Hợp ngữ (Disassembler)
- **Lệnh thực hiện**: `objdump -d -M intel memory_layout`
- **Dịch ngược hàm `dummy_function`**:
  ```assembly
  00000000000013a0 <dummy_function>:
      13a0:  endbr64     ; Bảo mật Control-flow Enforcement
      13a4:  ret         ; Lệnh Return quay về hàm gọi
  ```

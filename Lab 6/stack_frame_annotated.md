# Khảo Sát Chi Tiết Stack Frame trong Linux x86_64

Tài liệu này giải thích quy ước gọi hàm (**System V AMD64 ABI Calling Convention**) và chú giải chi tiết cấu trúc **Stack Frame** từ mã Hợp ngữ sinh bởi `gcc -S`.

---

## 1. Sơ đồ Cấu trúc Stack Frame (Bộ nhớ từ Cao xuống Thấp)

```text
  [ĐỊA CHỈ CAO]
  ┌─────────────────────────────────────────────────────────────┐
  │  Tham số thứ 8 (h = 8)                 [+24(%rbp)]          │  <-- Truyền qua Stack
  ├─────────────────────────────────────────────────────────────┤
  │  Tham số thứ 7 (g = 7)                 [+16(%rbp)]          │  <-- Truyền qua Stack
  ├─────────────────────────────────────────────────────────────┤
  │  RETURN ADDRESS (Địa chỉ quay về)      [ +8(%rbp)]          │  <-- Tự động đẩy bởi lệnh `call`
  ├─────────────────────────────────────────────────────────────┤
  │  SAVED %RBP (Khung cơ sở cũ của main)  [  0(%rbp)] <══ %rbp │  <-- Đẩy bởi `push rbp; mov rbp, rsp`
  ├─────────────────────────────────────────────────────────────┤
  │  Biến cục bộ 2 (result)                [ -4(%rbp)]          │
  ├─────────────────────────────────────────────────────────────┤
  │  Biến cục bộ 1 (sum)                   [ -8(%rbp)]          │
  ├─────────────────────────────────────────────────────────────┤
  │  Lưu tham số 1 (a) từ %edi             [-20(%rbp)]          │
  ├─────────────────────────────────────────────────────────────┤
  │  Lưu tham số 2 (b) từ %esi             [-24(%rbp)]          │
  ├─────────────────────────────────────────────────────────────┤
  │  Lưu tham số 3 (c) từ %edx             [-28(%rbp)]          │
  ├─────────────────────────────────────────────────────────────┤
  │  Lưu tham số 4 (d) từ %ecx             [-32(%rbp)]          │
  ├─────────────────────────────────────────────────────────────┤
  │  Lưu tham số 5 (e) từ %r8d             [-36(%rbp)]          │
  ├─────────────────────────────────────────────────────────────┤
  │  Lưu tham số 6 (f) từ %r9d             [-40(%rbp)] <══ %rsp │
  └─────────────────────────────────────────────────────────────┘
  [ĐỊA CHỈ THẤP] (Stack phát triển đi xuống ↓)
```

---

## 2. Quy ước truyền tham số trong x86_64 (Calling Convention)

6 tham số đầu tiên luôn được truyền qua **6 Thanh Ghi (Registers)** theo thứ tự chuẩn:

| Thứ tự tham số | Tên biến C | Thanh ghi 64-bit | Thanh ghi 32-bit (int) | Vị trí trong hàm |
| :---: | :---: | :---: | :---: | :--- |
| **Tham số 1** | `a` | `%rdi` | **`%edi`** | Lưu vào `-20(%rbp)` |
| **Tham số 2** | `b` | `%rsi` | **`%esi`** | Lưu vào `-24(%rbp)` |
| **Tham số 3** | `c` | `%rdx` | **`%edx`** | Lưu vào `-28(%rbp)` |
| **Tham số 4** | `d` | `%rcx` | **`%ecx`** | Lưu vào `-32(%rbp)` |
| **Tham số 5** | `e` | `%r8`  | **`%r8d`** | Lưu vào `-36(%rbp)` |
| **Tham số 6** | `f` | `%r9`  | **`%r9d`** | Lưu vào `-40(%rbp)` |
| **Tham số 7** | `g` | *(Không còn thanh ghi)* | **Truyền qua STACK** | Nằm ở **`+16(%rbp)`** |
| **Tham số 8** | `h` | *(Không còn thanh ghi)* | **Truyền qua STACK** | Nằm ở **`+24(%rbp)`** |

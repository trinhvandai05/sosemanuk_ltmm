- des_tables.c, tao_bang_*.c: bang DES (IP, FP, E tao bang vong lap)
- moi ham mot file .c rieng (chi dung stdio.h va math.h)
- test_des.c: test tung ham, DES 1 khoi va DES-CBC nhieu khoi (in tung trang thai)
- Can cai dat GCC va chay lenh trong thu muc du an.
- Windows PowerShell:
  ```powershell
  $src = Get-ChildItem -Filter *.c | ForEach-Object { $_.FullName }
  gcc $src -o test_des.exe -lm
  if ($LASTEXITCODE -eq 0) { .\test_des.exe }
  ```
- Linux/macOS:
  ```sh
  gcc *.c -o test_des -lm
  ./test_des
  ```
- Chuong trinh chay cac test truoc, sau do yeu cau nhap:
  1. Noi dung muon ma hoa (toi da 1016 byte).
  2. Khoa DES gom 16 ky tu hex.
  3. IV gom 16 ky tu hex.
- Sau do chuong trinh in tung vong ma hoa va giai ma DES-CBC.
- ham des : 
 input ( 64 bit ) -> IP -> L0 || R0 (32 bit) -> mang feistel 16 vòng + sinh khoá K1,..K16 -> R16 ||L16 -> FP - > bản mã 64 bit
- des_tables.c, tao_bang_*.c: bang DES (IP, FP, E tao bang vong lap)
- moi ham mot file .c rieng (chi dung stdio.h va math.h)
- test_des.c: test tung ham, DES 1 khoi va DES-CBC nhieu khoi (in tung trang thai)
- cach chay: gcc *.c -o test_des.exe -lm && ./test_des.exe
- sau khi cac test chay xong, nhap noi dung, khoa DES va IV; khoa va IV la 16 ky tu hex
- chuong trinh in tung vong ma hoa va giai ma DES-CBC
- ham des : 
 input ( 64 bit ) -> IP -> L0 || R0 (32 bit) -> mang feistel 16 vòng + sinh khoá K1,..K16 -> R16 ||L16 -> FP - > bản mã 64 bit
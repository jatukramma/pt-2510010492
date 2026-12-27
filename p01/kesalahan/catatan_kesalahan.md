|     Berkas     | Jenis kesalahan | Pesan yang muncul (salin baris pertamanya) | Cara kamu mengetahuinya |
| :------------: | :-------------: | :----------------------------------------: | :---------------------: |
| k1_sintaks.cpp | ketinggalan ";" |        k1_sintaks.cpp:6:19: error:         |

      expected ';' at end of declaration
    6 |     int nilai = 80
      |                   ^
      |                   ;

1 error generated. | membaca pesan eror nya, dimana angka 6 itu menyatakan kesalahan pada bari keberapa, dan 19 itu menyatakan urutan kesalanan dari penulisan pertama pada abari tersebut. |
| k2_nama.cpp | ada variabel yang tidak lengkap, dan pengejaan nama yang kurnang tepat | k2_nama.cpp:8:31: error: use of
undeclared identifier 'Nilai'; did you mean
'nilai'?
8 | std::cout << "Nilai: " << Nilai << "\n";
| ^~~~~
| nilai
k2_nama.cpp:7:9: note: 'nilai'
declared here
7 | int nilai = 80;
| ^
k2_nama.cpp:9:31: error: use of
undeclared identifier 'bonus'
9 | std::cout << "Bonus: " << bonus << "\n";
| ^~~~~
2 errors generated. | mebaca pesan eror seperti yang di k1_sintaks.cpp |
| k3_runtime.cpp | berjalan normal | hasil pembagain 4 menghasilkan 60 dedangkan embagian 0 menghasilkan 0 | membaca pesan dari terminal |
| k4-logika.cpp | menambah angka dibelakang koma | pesan yang muncul adalaha hasi yang tidak mengunakan koma | menguah int menjadi double |

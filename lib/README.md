# mzd88 メモリ操作API

通常のCLIは従来どおり単一ファイルでビルドできます。

~~~sh
cc -O2 mzd88.c -o mzd88
~~~

メモリ上で標準2DDのイメージを作る場合だけ、次のようにビルドします。

~~~sh
cc -std=c11 -O2 -DMZD88_LIBRARY -c mzd88.c -o mzd88.o
cc -std=c11 -Ilib application.c mzd88.o -o application
~~~

呼び出し側は mzd88.h をインクルードし、失敗時に復帰しない mzd88_error を実装します。
mzd88_blank に日時を渡し、mzd88_mkdir と mzd88_add でファイルを登録します。
戻り値の画像バッファは MZD88_SIZE バイトです。保存後は mzd88_close で解放します。
同時に扱える画像は1枚です。複数スレッドでの共有には対応していません。
レコードと割当表の直接操作は、整合性を呼び出し側で管理できる場合に限ります。

## 使い方と確認

`mzd88_add` の mode は OBJ=1、BTX=2、BSD=3、BRD=4 です。1ファイルの長さは 0～65535 バイトです。
パスには作成済みのディレクトリを指定してください。同名ファイルの上書きは行いません。
入力バッファは呼び出し側で管理し、長さが 0 でも有効なポインタを渡します。
エラー時は生成途中の画像を保存せず、次の作成時に再初期化します。

リポジトリ直下から次の手順で、サンプルを兼ねた試験を実行できます。

~~~sh
cc -std=c11 -O2 -DMZD88_LIBRARY mzd88.c lib/test.c -o test-mzd88
./test-mzd88
~~~

Visual Studio 2022 の開発者コマンドプロンプトでは次のように実行します。

~~~bat
cl /nologo /utf-8 /std:c11 /O2 /DMZD88_LIBRARY mzd88.c lib\test.c /Fe:test-mzd88.exe
test-mzd88.exe
~~~

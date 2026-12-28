## License & Upstream Reference

This repository contains modified U-Boot (including SPL) source code for the **StarFive JH7110** SoC, licensed under the **GNU General Public License v2.0 or later (GPL-2.0+)**.

* **Upstream Project:** [Das U-Boot](https://denx.de)
* **Vendor Fork (JH7110):** [StarFive Tech U-Boot](https://github.com)

All original copyright notices and SPDX license identifiers in the source files have been preserved. See the `Licenses/` directory for full license terms.

※構築にあたってどこから持ってきたのかをど忘れしており（HDD潰してしまって追えなくなり）、問題ありましたらご指摘ください。

状況：star fiveのマイコン（risc-v・jh7110）のベアメタル開発中、ソースはGeminiさん、検証は中年が担当

・UARTにてある程度は認識、文字入力確認済
・使っているもの：gdb,picocom,JTAGデバッガ、マイクロSDなど
・難航中：HDMI出力、USB入出力あたり

とりあえず久々のGit管理でソース上げる方法を忘れている件について小24時間

=========================

■諸々な開発過程でのつまづいてたところなど

・u-bootさんのソースを流用している部分があるのでライセンスは注意

物理的に必要のないものを削りたい（動かしたくない）って言ったら、ローダーより前のSPLまでいじるはめになり
自作しようと思ったけど無理だったので別の方法をとった次第。

※別の手段→dtbの中身を見てコメントアウト

=========================

・SDカードで動作チェック中

他のlinuxOSさんでも記載があったが、SDカードでこのボードを組み込もうとした場合
メモリ位置の指定が必要なので注意が必要。
割と人多そうなlinuxOSは多分自動でしてくれるんじゃないかなと推論中。

上で述べた改変dtbも起動させる本体も位置指定しないといけないというので、UPしたファイルを実機で試したいときの
コピペですむコマンドが以下。

本体はkernelフォルダの中でmakeしているので、焼きこむときターミナルのフォルダ指定だけ注意。

あとボードのGPIO（どのファイルから読み込むか指定するピン）も調整する必要がある。
1番がボードの内側、2番がボードの外側に倒すで起動確認。確かONって書いてあるほうがOFFで迷子になってた気がするので位置を記載しておく。


#以下コマンド

ls /dev/mmcblk*

mkimage -f image.its u-boot.itb（.dtb へ再コンパイル）

sudo sgdisk --zap-all /dev/mmcblk0（SDカードのパーティション情報を完全にクリーンに）

sudo sgdisk -g /dev/mmcblk0（土台となる器（GPT）を作成）

sudo sgdisk --new=1:2048:+8192 --typecode=1:2E54B353-1271-4842-806F-E436D6AF6985 --change-name=1:"spl_boot" /dev/mmcblk0　（第1パーティション（SPL用：サイズ4MB））

sudo sgdisk --new=2:10240:+8192 --typecode=2:BC13C2FF-59E6-4262-A352-B275FD6F7172 --change-name=2:"uboot_fit" /dev/mmcblk0　（第2パーティション（ITB用：サイズ4MB）※GUIDを変更）

sudo dd if=u-boot-spl.bin.normal.out of=/dev/mmcblk0p1 bs=1M conv=fsync　（SPLを第1パーティションに書き込み）

sudo dd if=u-boot.itb of=/dev/mmcblk0p2 bs=1M conv=fsync　（自作のITB（ローダ）を第2パーティションに書き込み）

sync　（念のためOSのキャッシュを完全に同期させる）

=========================

・JTAGでのデバッグについて

FT2232HLのボードをアリババさんで購入。1000円とかのケーブルじゃ動かないので注意が必要。
確か3000円くらいの、配線あるタイプのやつ。配線も苦戦したので画像残しておきたいがUPできるのか分かってない中年の脳みそ...

起動はoherのファイルに入っているopenocd。
これもネットに落ちているものじゃ動かなかったのでGeminiさんに調べてもらい、作ってもらった。
多分中年の理解力のなさが問題。
起動時のコマンドは以下。

sudo openocd -f ./custom.cfg

※上手く起動できないとき：openocd -f your_config.cfg -c "riscv set_command_timeout_sec 20"
※上手く起動できないときはキルして起動する：sudo pkill -9 openocd

=========================

余談だがhartの4つ起動を試そうとして失敗し、Geminiさんにお前にはまだ早いって言われた記憶がある
このボード、hartが5つあるんですよね....（起動コアがあって設定ややこしい）

・問題発生時の検証について
GDBを利用。riscv設定をする必要があるのでそれだけ注意
一応コマンドを置いておく。

なんで検証用に2個？ってところは
物理はJATGでチェック、OSの問題はGDBでチェックという認識だったけど合ってる・・・？

gdb-multiarch（GDB起動する）

set architecture riscv:rv64　（riscvの設定をしてgdbが動かせるように）

target extended-remote :3333　（これで自分は入れたけど、どうなんだろ）

=========================

最後に、picocomのコマンドくらいかな？
これも実機に別でUARTの配線かませてチェックしている。なので今ボードは配線だらけである...
こっちは500円以下の安いやつでよかった気がする。

ls /dev/ttyUSB*　（デバイス名（名前）を特定・出ない場合→　ls /dev/ttyACM*）

sudo picocom -b 115200 /dev/ttyUSB0　（picocom を起動する）

=========================

というメモ書きを整理しただけの内容。
また何か追記事項が必要だったら記載する。

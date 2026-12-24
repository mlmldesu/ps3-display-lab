# PS3 Hello World

黒い画面の中央に白字で「Hello world!」を表示するPS3用ホームブリューです。
PS3に接続したキーボードで **F4** を押すと終了してXMBに戻ります。

## ビルド

[PS3DEV](https://github.com/ps3dev/ps3dev) を展開し、展開先に合わせて次のコマンドを実行します。

```sh
export PS3DEV=/usr/local/ps3dev
export PSL1GHT="$PS3DEV"
make
```

Ubuntu 24.04（x86_64）とPS3DEV nightly-2026-12-18でビルドを確認しました。
PS3実機での動作は未確認です。

## 起動

ホームブリュー対応のPS3に `hello.gnpdrm.pkg` をインストールし、
XMBの「ゲーム」から「Hello world!」を起動します。

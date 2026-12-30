# GumballVoice II

歌詞とメロディを入れると歌う、Logic Pro 用の AU 音源（開発中）。

## 現在の段階: ステップ1

Logic で開けて音が出るかを確かめるための最小版です。鍵盤を弾くと単純な音が鳴ります。歌声・ピアノロール・歌詞入力はまだありません。

## 組み立て

GitHub Actions の Mac で自動的に組み立て、`auval` で検証します。完成品は各実行結果の Artifacts にあります（Apple Silicon / Intel 両対応、macOS 12 以降）。

手元で組み立てる場合（Xcode が必要）:

    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --target GumballVoiceII_AU

使用フレームワーク: [JUCE](https://juce.com) 9

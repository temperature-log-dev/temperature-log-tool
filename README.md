# 温度異常検知ログツール

## 概要

入力された温度データをもとに、正常・注意・異常を判定し、結果をCSVファイルへ出力するC言語のCLIツールです。

温度データを1件ずつ入力し、判定結果を画面に表示します。  
また、入力ごとにCSVファイルへログを保存し、最後に入力件数・最大値・最小値・平均値を表示します。

本ツールでは、Cプログラムで出力したCSVログをSQLiteに取り込み、SQLで検索・集計する流れも用意しています。

```text
Cプログラム
↓
data.csv
↓
SQLite
↓
SQLによる検索・集計
```

## 主な機能

- 温度データの入力受付
- 温度に応じた状態判定
- 入力件数、最大値、最小値、平均値の表示
- CSVファイルへのログ出力
- q入力による終了
- CSVログのSQLite取り込み
- SQLによる検索・集計

## 判定基準

| 温度 | 判定 |
|---|---|
| 25.0℃未満 | NORMAL |
| 25.0℃以上 30.0℃未満 | WARNING |
| 30.0℃以上 | ERROR |

## CSV出力形式

CSVは後続でDBに取り込むことを想定しているため、ヘッダー行は出力せず、データ行のみを出力します。

出力項目は以下の通りです。

| 項目 | 内容 |
|---|---|
| id | 入力順の連番 |
| temperature | 入力された温度 |
| status | 判定結果 |

出力例：

```csv
1,20.000000,NORMAL
2,25.000000,WARNING
3,30.000000,ERROR
```

## ファイル構成

```text
temp_logger/
├─ main.c
├─ temperature.c
├─ temperature.h
├─ log.c
├─ log.h
├─ README.md
└─ sql/
   ├─ schema.sql
   ├─ import.sql
   └─ queries.sql
```

## 各ファイルの役割

| ファイル | 役割 |
|---|---|
| main.c | 入力受付、全体制御、統計表示、ファイルオープン・クローズ |
| temperature.c | 温度判定、判定結果の文字列変換、統計情報の更新、平均値計算 |
| temperature.h | enum、構造体、関数プロトタイプ宣言 |
| log.c | CSVログ出力処理 |
| log.h | ログ出力関数のプロトタイプ宣言 |
| sql/schema.sql | SQLite用のtemperature_logsテーブル作成 |
| sql/import.sql | data.csvをtemperature_logsテーブルへ取り込み |
| sql/queries.sql | 取り込んだログに対する検索・集計SQL |

## コンパイル方法

本ツールは、ソースファイルを分割しているため、以下のようにオブジェクトファイルを作成してからリンクします。

### 1. オブジェクトファイルの作成

```bash
gcc -c temperature.c
gcc -c log.c
```

### 2. 実行ファイルの作成

```bash
gcc main.c temperature.o log.o -o temp_logger
```

### 3. 実行方法

Windows PowerShellで実行する場合：

```powershell
.\temp_logger.exe
```

なお、以下のように1回のコマンドでコンパイルすることもできます。

```bash
gcc main.c temperature.c log.c -o temp_logger
```

## 実行方法

プログラムを実行すると、温度の入力を求められます。  
終了する場合は `q` を入力します。

実行例：

```text
温度を入力してください（qで終了）：20
20.000000°C → NORMAL
温度を入力してください（qで終了）：25
25.000000°C → WARNING
温度を入力してください（qで終了）：30
30.000000°C → ERROR
温度を入力してください（qで終了）：q

入力を終了しました
回数　：3
最大値：30.000000
最小値：20.000000
平均値：25.000000
```

実行後、以下のような `data.csv` が出力されます。

```csv
1,20.000000,NORMAL
2,25.000000,WARNING
3,30.000000,ERROR
```

## SQL連携

本ツールでは、Cプログラムで出力した `data.csv` をSQLiteに取り込み、SQLで検索・集計できるようにしています。

実務ではOracle SQLを使用していますが、本成果物では第三者が手元で再現しやすいようにSQLiteを使用しています。  
扱っているSQLは、判定別件数、最大値・最小値・平均値、ERRORログ抽出など、DB製品に依存しにくい基本的な検索・集計処理です。

## SQLファイル

### sql/schema.sql

`temperature_logs` テーブルを作成します。

```sql
DROP TABLE IF EXISTS temperature_logs;

CREATE TABLE temperature_logs (
    id INTEGER PRIMARY KEY,
    temperature REAL NOT NULL,
    status TEXT NOT NULL
);
```

### sql/import.sql

Cプログラムで出力した `data.csv` を `temperature_logs` テーブルへ取り込みます。

```sql
.mode csv
.import data.csv temperature_logs
```

※ `import.sql` は通常のSQL文だけでなく、SQLite CLI用のコマンドを含みます。

### sql/queries.sql

取り込んだログに対して、検索・集計を行います。

主な内容：
- 全件表示
- 判定別件数の集計
- 最大値・最小値・平均値の算出
- ERRORログの抽出
- WARNING以上のログ抽出
- 温度の高い順での表示

## SQLiteでの実行手順

PowerShellでは `<` によるリダイレクトが使えない場合があるため、`.read` を使って実行します。

### 1. テーブル作成

```powershell
sqlite3 temperature_logs.db ".read sql/schema.sql"
```

### 2. CSV取り込み

```powershell
sqlite3 temperature_logs.db ".read sql/import.sql"
```

### 3. 検索・集計SQLの実行

```powershell
sqlite3 temperature_logs.db ".read sql/queries.sql"
```

## SQL実行結果例

判定別件数の例：

```text
╭─────────┬───────╮
│ status  │ count │
╞═════════╪═══════╡
│ ERROR   │     1 │
│ NORMAL  │     1 │
│ WARNING │     1 │
╰─────────┴───────╯
```

最大値・最小値・平均値の例：

```text
╭─────────────────┬─────────────────┬─────────────────╮
│ max_temperature │ min_temperature │ avg_temperature │
╞═════════════════╪═════════════════╪═════════════════╡
│            30.0 │            20.0 │            25.0 │
╰─────────────────┴─────────────────┴─────────────────╯
```

ERRORのみ抽出する例：

```text
╭────┬─────────────┬────────╮
│ id │ temperature │ status │
╞════╪═════════════╪════════╡
│  3 │        30.0 │ ERROR  │
╰────┴─────────────┴────────╯
```

## 設計方針

本ツールでは、入力された温度データを全件メモリ上に保持せず、入力ごとにCSVへ逐次出力する方式を採用しています。

Cプログラム側では、以下の処理を担当します。

- 温度データの入力受付
- 温度判定
- 統計情報の更新
- CSVログ生成

出力したCSVは後続でSQLiteに取り込み、SQLで検索・集計できる構成にしています。

このように、C側では端末側のログ生成処理を担当し、DB側ではログの保管・検索・集計を行うように役割を分けています。

## CSVにヘッダー行を出力しない理由

CSVはDB取り込みを想定しているため、ログ本体にはヘッダー行を出力せず、データ行のみを出力しています。

カラム定義はREADMEに記載し、CSV本体は取り込みやすいデータ行のみの形式にしています。

## 統計情報の扱い

入力された温度データは、全件をメモリ上に保持しません。

その代わりに、以下の統計情報だけをプログラム内で保持します。

- count：入力件数
- sum：温度の合計
- max：最大温度
- min：最小温度

平均値は、最後に `sum / count` で計算します。

この設計により、入力件数が増えても、全件を配列に保持し続ける必要がありません。

## 今後の改善案

- `atof()` ではなく、より安全な数値変換処理を使う
- 数値以外の入力チェックを強化する
- CSVファイル名を定数化する
- 書き込み失敗時のエラー処理を改善する
- SQL集計結果の出力例を増やす
- CからDBへ直接接続する方式も検討する

## 工夫した点

- 入力データを全件保持せず、CSVへ逐次出力する構成にした
- C側とDB側の役割を分け、後続で検索・集計しやすい形にした
- DB取り込みを考慮し、CSV本体にはヘッダー行を出力しない形式にした
- 温度ログを端末側で判定し、DB側で活用する流れを意識した

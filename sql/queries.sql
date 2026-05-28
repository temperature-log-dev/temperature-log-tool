-- 全件表示
SELECT id,
       temperature,
       status
  FROM temperature_logs;

-- 判定別件数
SELECT status,
       count(0) AS count
  FROM temperature_logs
 GROUP BY status;

-- 最大値・最小値・平均値
SELECT MAX(temperature) AS max_temperature,
       MIN(temperature) AS min_temperature,
       AVG(temperature) AS avg_temperature
  FROM temperature_logs;

-- ERRORのみ抽出
SELECT id,
       temperature,
       status
  FROM temperature_logs
 WHERE status = 'ERROR';

-- WARNING以上を抽出
SELECT id,
       temperature,
       status
  FROM temperature_logs
 WHERE status IN ('ERROR','WARNING');

-- 温度の高い順に表示
SELECT id,
       temperature,
       status
  FROM temperature_logs
 ORDER BY temperature DESC;

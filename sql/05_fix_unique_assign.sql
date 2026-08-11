-- =============================================
-- 迁移脚本：duty_assignments 唯一约束升级
-- 目的：一个时段只能分配一个人（配合乐观锁，防止并发下重复分配）
-- 适用：已在旧结构（uk_assign: duty_slot_id+student_id）下建过库的环境
-- 用法：mysql -u root -p < sql/05_fix_unique_assign.sql
-- =============================================

USE duty_scheduler;

-- 1. （可选）先检查是否存在同一时段多条分配的脏数据
-- SELECT duty_slot_id, COUNT(*) AS cnt
-- FROM duty_assignments
-- GROUP BY duty_slot_id
-- HAVING cnt > 1;

-- 2. 清理脏数据：同一时段保留 id 最小的分配，其余删除
DELETE a1 FROM duty_assignments a1
JOIN duty_assignments a2
  ON a1.duty_slot_id = a2.duty_slot_id AND a1.id > a2.id;

-- 3. 删除旧唯一键，换成"时段唯一"
ALTER TABLE duty_assignments DROP INDEX uk_assign;
ALTER TABLE duty_assignments ADD UNIQUE KEY uk_slot (duty_slot_id);

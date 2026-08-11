-- =============================================
-- 学生工作办公室管理系统 - 核心查询示例
-- =============================================

USE duty_scheduler;

-- 1. 查询某周某天某时段 空闲学生（无课冲突的学生）
SELECT s.id, s.student_no, s.name, s.class_name
FROM students s
WHERE s.is_active = 1
  AND s.id NOT IN (
      SELECT c.student_id
      FROM courses c
      WHERE c.day_of_week = 3           -- 周三
        AND c.week_start <= 5 AND c.week_end >= 5  -- 覆盖第5周
        AND c.start_period < 6 AND c.end_period > 4 -- 与第5-6节冲突
  )
ORDER BY s.class_name, s.student_no;

-- 2. 查询第5周所有值班安排（含学生信息）
SELECT da.id, ds.week_num, ds.day_of_week, ds.start_period, ds.end_period,
       s.name AS student_name, s.student_no, s.class_name,
       u.username AS assigned_by, da.version
FROM duty_assignments da
JOIN duty_slots ds ON da.duty_slot_id = ds.id
JOIN students s    ON da.student_id = s.id
LEFT JOIN users u  ON da.assigned_by = u.id
WHERE ds.week_num = 5
ORDER BY ds.day_of_week, ds.start_period;

-- 3. 乐观锁更新示例（分配学生到值班时段）
--    先读取当前version，更新时比对
UPDATE duty_assignments
SET student_id = 3, version = version + 1
WHERE id = 1 AND version = 3;  -- version匹配才更新

-- 若 affected rows = 0，说明被其他人修改过，需重新加载

-- 4. 查询某学生的完整课表（第5周）
SELECT c.day_of_week, c.start_period, c.end_period,
       c.course_name, c.location, c.week_start, c.week_end
FROM courses c
WHERE c.student_id = 1 AND c.week_start <= 5 AND c.week_end >= 5
ORDER BY c.day_of_week, c.start_period;

-- 5. 操作日志查询（某时段的所有变更记录）
SELECT al.action, al.old_value, al.new_value,
       u.username, al.created_at
FROM audit_log al
LEFT JOIN users u ON al.user_id = u.id
WHERE al.table_name = 'duty_assignments' AND al.record_id = 1
ORDER BY al.created_at DESC;

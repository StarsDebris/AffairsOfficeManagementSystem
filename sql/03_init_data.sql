-- =============================================
-- 学生工作办公室管理系统 - 初始测试数据
-- =============================================

USE duty_scheduler;

-- 系统用户：仅预置管理员（密码 123456 的 SHA256 哈希）
-- 其余用户不再预置，由程序内"添加用户"功能创建
INSERT IGNORE INTO users (username, password, role) VALUES
('admin', '8d969eef6ecad3c29a3a629280e686cf0c3f5d5a86aff3ca12020c923adc6c92', 'admin');

-- 测试学生
INSERT IGNORE INTO students (student_no, name, class_name) VALUES
('2024001', '张三', '计算机科学1班'),
('2024002', '李四', '计算机科学1班'),
('2024003', '王五', '软件工程1班'),
('2024004', '赵六', '软件工程1班');

-- 值班时段：17周 × 7天 × 6段（每段2节次）= 714条
-- start_period = 1,3,5,7,9,11  end_period = start+1 = 2,4,6,8,10,12
INSERT IGNORE INTO duty_slots (week_num, day_of_week, start_period, end_period)
SELECT w.n, d.n, p.n * 2 - 1, p.n * 2
FROM
  (SELECT 1 n UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7
   UNION SELECT 8 UNION SELECT 9 UNION SELECT 10 UNION SELECT 11 UNION SELECT 12
   UNION SELECT 13 UNION SELECT 14 UNION SELECT 15 UNION SELECT 16 UNION SELECT 17) w
CROSS JOIN
  (SELECT 1 n UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6 UNION SELECT 7) d
CROSS JOIN
  (SELECT 1 n UNION SELECT 2 UNION SELECT 3 UNION SELECT 4 UNION SELECT 5 UNION SELECT 6) p;

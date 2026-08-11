-- =============================================
-- 学生工作办公室管理系统 - 建表脚本
-- =============================================

USE duty_scheduler;

-- 1. 用户表
CREATE TABLE IF NOT EXISTS users (
    id         INT AUTO_INCREMENT PRIMARY KEY COMMENT '系统用户编号',
    username   VARCHAR(50)  NOT NULL UNIQUE,
    password   VARCHAR(255) NOT NULL COMMENT 'SHA256哈希',
    role       ENUM('admin','editor') DEFAULT 'editor',
    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
    updated_at DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='系统用户';

-- 2. 学生表
CREATE TABLE IF NOT EXISTS students (
    id         INT AUTO_INCREMENT PRIMARY KEY COMMENT '学生编号',
    student_no VARCHAR(30)  NOT NULL UNIQUE COMMENT '学号',
    name       VARCHAR(50)  NOT NULL COMMENT '姓名',
    class_name VARCHAR(100) COMMENT '班级',
    phone      VARCHAR(20)  COMMENT '联系电话',
    is_active  TINYINT(1)   DEFAULT 1 COMMENT '是否活跃',
    created_at DATETIME     DEFAULT CURRENT_TIMESTAMP,
    updated_at DATETIME     DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    INDEX idx_class (class_name),
    INDEX idx_name  (name)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='学生信息';

-- 3. 课程表（从CSV导入）
CREATE TABLE IF NOT EXISTS courses (
    id           INT AUTO_INCREMENT PRIMARY KEY,
    student_id   INT          NOT NULL,
    course_code  VARCHAR(30)  COMMENT '课程号',
    course_name  VARCHAR(100) NOT NULL COMMENT '课程名',
    teacher      VARCHAR(50)  COMMENT '教师名',
    day_of_week  TINYINT      NOT NULL COMMENT '星期 1=周一 7=周日',
    start_period TINYINT      NOT NULL COMMENT '开始节次',
    end_period   TINYINT      NOT NULL COMMENT '结束节次',
    week_start   TINYINT      NOT NULL COMMENT '起始周 1-17',
    week_end     TINYINT      NOT NULL COMMENT '结束周 1-17',
    week_pattern VARCHAR(100) COMMENT '原始周模式 如1-6,8-15',
    location     VARCHAR(200) COMMENT '上课地点',
    created_at   DATETIME DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (student_id) REFERENCES students(id) ON DELETE CASCADE,
    INDEX idx_student    (student_id),
    INDEX idx_week       (week_start, week_end),
    INDEX idx_time_slot  (day_of_week, start_period, end_period),
    UNIQUE KEY uk_course (student_id, day_of_week, start_period, end_period, week_start, week_end)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='学生课程';

-- 4. 值班时段定义
CREATE TABLE IF NOT EXISTS duty_slots (
    id           INT AUTO_INCREMENT PRIMARY KEY,
    week_num     TINYINT      NOT NULL COMMENT '第几周 1-17',
    day_of_week  TINYINT      NOT NULL COMMENT '星期 1-7',
    start_period TINYINT      NOT NULL COMMENT '开始节次',
    end_period   TINYINT      NOT NULL COMMENT '结束节次',
    is_locked    TINYINT(1)   DEFAULT 0 COMMENT '是否锁定',
    created_at   DATETIME     DEFAULT CURRENT_TIMESTAMP,
    UNIQUE KEY uk_slot (week_num, day_of_week, start_period, end_period)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='值班时段';

-- 5. 值班分配（含乐观锁）
CREATE TABLE IF NOT EXISTS duty_assignments (
    id           INT AUTO_INCREMENT PRIMARY KEY,
    duty_slot_id INT      NOT NULL,
    student_id   INT      NOT NULL,
    assigned_by  INT      COMMENT '安排人 users.id',
    assigned_at  DATETIME DEFAULT CURRENT_TIMESTAMP,
    version      INT      NOT NULL DEFAULT 1 COMMENT '乐观锁版本号',
    FOREIGN KEY (duty_slot_id) REFERENCES duty_slots(id) ON DELETE CASCADE,
    FOREIGN KEY (student_id)   REFERENCES students(id)   ON DELETE CASCADE,
    FOREIGN KEY (assigned_by)  REFERENCES users(id)      ON DELETE SET NULL,
    -- ★ 一个时段只能分配一个人（并发防重的数据库层保证）
    UNIQUE KEY uk_slot (duty_slot_id),
    INDEX idx_slot (duty_slot_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='值班分配';

-- 6. 操作审计日志
CREATE TABLE IF NOT EXISTS audit_log (
    id         INT AUTO_INCREMENT PRIMARY KEY,
    user_id    INT,
    action     VARCHAR(20)  NOT NULL COMMENT 'INSERT/DELETE/UPDATE/LOCK',
    table_name VARCHAR(50)  NOT NULL,
    record_id  INT,
    old_value  TEXT COMMENT '变更前的值',
    new_value  TEXT COMMENT '变更后的值',
    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE SET NULL,
    INDEX idx_time (created_at),
    INDEX idx_table_record (table_name, record_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='操作审计日志';

# =============================================================
# 打包发布版：编译 → windeployqt 部署 Qt 依赖 → 复制 MySQL 客户端库
# 用法（在项目根目录）：
#   powershell -ExecutionPolicy Bypass -File tools/package.ps1
# 可选：-SkipBuild 跳过编译，只重新部署依赖
# 说明：SDK 路径从 local_paths.cmake 读取，找不到则用环境变量
# =============================================================

param(
    [switch]$SkipBuild
)

$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
$release = Join-Path $root "release"

# ── 1. 读取 SDK 路径（local_paths.cmake 优先，其次环境变量）──
$qt = $env:QT_DIR
$mysql = $env:MYSQL_DIR
if (-not $qt -or -not $mysql) {
    $lpPath = Join-Path $root "local_paths.cmake"
    if (Test-Path $lpPath) {
        foreach ($line in Get-Content $lpPath) {
            if ($line -match 'QT_DIR.*"([^"]+)"')   { $qt = $Matches[1] }
            if ($line -match 'MYSQL_DIR.*"([^"]+)"') { $mysql = $Matches[1] }
        }
    }
}
if (-not $qt)   { throw "找不到 QT_DIR：请检查 local_paths.cmake 或设置环境变量" }
if (-not $mysql) { throw "找不到 MYSQL_DIR：请检查 local_paths.cmake 或设置环境变量" }

# ── 2. 编译 ──
if (-not $SkipBuild) {
    Write-Host "==> 编译中..."
    Push-Location (Join-Path $root "build")
    ninja
    if ($LASTEXITCODE -ne 0) { throw "编译失败" }
    Pop-Location
}

# ── 3. 清空并重建 release 目录（避免旧 DLL 残留）──
Write-Host "==> 重建 release 目录..."
if (Test-Path $release) {
    Remove-Item (Join-Path $release "*") -Recurse -Force
}
New-Item -ItemType Directory -Force -Path $release | Out-Null

# ── 4. 复制 exe 并用 windeployqt 部署 Qt 运行库 ──
Copy-Item (Join-Path $root "build\DutyScheduler.exe") $release -Force
$windeployqt = Join-Path $qt "bin\windeployqt.exe"
if (-not (Test-Path $windeployqt)) { throw "找不到 windeployqt: $windeployqt" }
Write-Host "==> 部署 Qt 依赖..."
& $windeployqt --release --no-translations --dir $release (Join-Path $release "DutyScheduler.exe")
if ($LASTEXITCODE -ne 0) { throw "windeployqt 失败" }

# ── 5. 复制 MySQL 客户端库（QMYSQL 驱动运行必需）──
$libmysql = Join-Path $mysql "lib\libmysql.dll"
if (-not (Test-Path $libmysql)) { throw "找不到 libmysql.dll: $libmysql" }
Copy-Item $libmysql $release -Force

# ── 6. 附上 config 模板，方便朋友直接改 ──
Copy-Item (Join-Path $root "config.ini.example") (Join-Path $release "config.ini.example") -Force

# ── 7. 压缩（有 7z 才压缩，否则 release 目录已可用）──
$sevenZip = Get-Command 7z -ErrorAction SilentlyContinue
if (-not $sevenZip) { $sevenZip = Get-Command 7za -ErrorAction SilentlyContinue }
if ($sevenZip) {
    $out = Join-Path $root "DutyScheduler-发布版.7z"
    Write-Host "==> 压缩中..."
    Push-Location $root
    & $sevenZip.Source a -t7z -y $out (Join-Path $release "*")
    if ($LASTEXITCODE -eq 0) {
        # 把数据库脚本、初始化工具、部署手册一起打进压缩包
        & $sevenZip.Source a -t7z -y $out sql tools\init_db.bat docs\deployment\部署手册.md
    }
    Pop-Location
    if ($LASTEXITCODE -eq 0) { Write-Host "打包完成: $out" }
} else {
    # 没有 7z 时用 PowerShell 自带 Compress-Archive 打 zip（Windows 原生可解压）
    $out = Join-Path $root "DutyScheduler-发布版.zip"
    Write-Host "==> 未找到 7z，改用 Compress-Archive 打包 zip..."
    $items = @(
        $release,
        (Join-Path $root "sql"),
        (Join-Path $root "tools\init_db.bat"),
        (Join-Path $root "docs\deployment\部署手册.md")
    )
    Compress-Archive -Path $items -DestinationPath $out -Force
    Write-Host "打包完成: $out"
}

Write-Host "发布目录: $release"

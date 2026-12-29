$ErrorActionPreference = "Continue"
$gcc = "C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\gcc.exe"
$root = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $root

Write-Host "=== Generating Q3 edits.txt ==="
node "$root\generate_inputs.js"

# ---------------- Q1 ----------------
Write-Host "=== Building & Running Q1 ==="
Push-Location "$root\Q1_Hostel_Mess_Billing"
$w = & $gcc -std=c99 -Wall -Wextra -O2 q1_mess_billing.c -o q1_mess_billing.exe 2>&1
"Q1 compile warnings/errors:`n$($w -join "`n")" | Tee-Object -FilePath compile_q1.txt
.\q1_mess_billing.exe | Out-File -Encoding utf8 output_q1.txt
Write-Host "Q1 done (exit=$LASTEXITCODE)"
Pop-Location

# ---------------- Q2 ----------------
Write-Host "=== Building & Running Q2 ==="
Push-Location "$root\Q2_Hospital_OPD_Queue"
$w1 = & $gcc -std=c99 -Wall -Wextra -O2 -DQUEUE_CAPACITY=5 driver.c queue_array.c -o q2_array.exe 2>&1
$w2 = & $gcc -std=c99 -Wall -Wextra -O2 -DQUEUE_CAPACITY=5 driver.c queue_linked.c -o q2_linked.exe 2>&1
$w3 = & $gcc -std=c99 -Wall -Wextra -O2 -DQUEUE_CAPACITY=1 -DSKIP_BENCH driver.c queue_array.c -o q2_cap1.exe 2>&1
$w4 = & $gcc -std=c99 -Wall -Wextra -O2 -DQUEUE_CAPACITY=2 -DSKIP_BENCH driver.c queue_array.c -o q2_cap2.exe 2>&1
"Q2 compile:`narray: $w1`nlinked: $w2`ncap1: $w3`ncap2: $w4" | Out-File -Encoding utf8 compile_q2.txt
.\q2_array.exe  | Out-File -Encoding utf8 output_q2_array.txt
.\q2_linked.exe | Out-File -Encoding utf8 output_q2_linked.txt
.\q2_cap1.exe   | Out-File -Encoding utf8 output_q2_cap1.txt
.\q2_cap2.exe   | Out-File -Encoding utf8 output_q2_cap2.txt
Write-Host "Q2 done (exit=$LASTEXITCODE)"
Pop-Location

# ---------------- Q3 ----------------
Write-Host "=== Building & Running Q3 ==="
Push-Location "$root\Q3_Text_Editor_Undo"
$wc1 = & $gcc -std=c99 -Wall -Wextra -c stack.c -o stack.o 2>&1
$wc2 = & $gcc -std=c99 -Wall -Wextra -c main.c -o main.o 2>&1
$wc3 = & $gcc -std=c99 -Wall -Wextra stack.o main.o -o editor_array.exe 2>&1
$wc4 = & $gcc -std=c99 -Wall -Wextra -c stack_linked.c -o stack_linked.o 2>&1
$wc5 = & $gcc -std=c99 -Wall -Wextra stack_linked.o main.o -o editor_linked.exe 2>&1
$badErr = & $gcc -std=c99 -Wall -Wextra -c bad.c -o bad.o 2>&1
"Q3 compile:`nstack.c: $wc1`nmain.c: $wc2`nlink_arr: $wc3`nstack_linked.c: $wc4`nlink_ll: $wc5" | Out-File -Encoding utf8 compile_q3.txt
"Command: gcc -std=c99 -Wall -Wextra -c bad.c -o bad.o`n$($badErr -join "`n")" | Out-File -Encoding utf8 output_q3_bad.txt

.\editor_array.exe  | Out-File -Encoding utf8 output_q3_array.txt
.\editor_linked.exe | Out-File -Encoding utf8 output_q3_linked.txt
$diffOut = fc.exe output_q3_array.txt output_q3_linked.txt 2>&1
$diffOut | Out-File -Encoding utf8 output_q3_diff.txt

# Task 10: Leak check with custom tracker (TDM-GCC 4.9.2 has no ASan/Valgrind)
& $gcc -std=c99 -Wall -Wextra -DTRACK_MEM stack.c main.c -o editor_trk_ok.exe 2>&1 | Out-Null
& $gcc -std=c99 -Wall -Wextra -DTRACK_MEM -DOMIT_DESTROY stack.c main.c -o editor_trk_leak.exe 2>&1 | Out-Null
$t_ok   = .\editor_trk_ok.exe
$t_leak = .\editor_trk_leak.exe
"=== WITH st_destroy() ===" | Out-File -Encoding utf8 output_q3_mem.txt
$t_ok | Select-Object -Last 8 | Out-File -Append -Encoding utf8 output_q3_mem.txt
"`n=== WITHOUT st_destroy() (intentional leak) ===" | Out-File -Append -Encoding utf8 output_q3_mem.txt
$t_leak | Select-Object -Last 9 | Out-File -Append -Encoding utf8 output_q3_mem.txt

# Task 11: Growth policy benchmark
& $gcc -std=c99 -Wall -Wextra -O2 -DBENCH_GROW stack.c bench_grow.c -o bench_double.exe 2>&1 | Out-Null
& $gcc -std=c99 -Wall -Wextra -O2 -DBENCH_GROW -DGROW_FIXED10 stack.c bench_grow.c -o bench_fixed10.exe 2>&1 | Out-Null
.\bench_double.exe | Out-File -Encoding utf8 output_q3_bench.txt
.\bench_fixed10.exe | Out-File -Append -Encoding utf8 output_q3_bench.txt
Write-Host "Q3 done"
Pop-Location

# ---------------- Q4 ----------------
Write-Host "=== Building & Running Q4 ==="
Push-Location "$root\Q4_Smart_Campus"
$w = & $gcc -std=c99 -Wall -Wextra -O2 q4_smart_campus.c -o q4_smart_campus.exe 2>&1
"Q4 compile:`n$($w -join "`n")" | Out-File -Encoding utf8 compile_q4.txt
.\q4_smart_campus.exe | Out-File -Encoding utf8 output_q4.txt
Write-Host "Q4 done (exit=$LASTEXITCODE)"
Pop-Location

# ---------------- Q5 ----------------
Write-Host "=== Building & Running Q5 ==="
Push-Location "$root\Q5_Cinema_Seats_Sparse"
$w = & $gcc -std=c99 -Wall -Wextra -O2 q5_cinema_sparse.c -o q5_cinema_sparse.exe 2>&1
"Q5 compile:`n$($w -join "`n")" | Out-File -Encoding utf8 compile_q5.txt
.\q5_cinema_sparse.exe | Out-File -Encoding utf8 output_q5.txt
Write-Host "Q5 done (exit=$LASTEXITCODE)"
Pop-Location

# ---------------- Q6 ----------------
Write-Host "=== Building & Running Q6 ==="
Push-Location "$root\Q6_Recursion_Backup"
$w = & $gcc -std=c99 -Wall -Wextra -O2 q6_recursion.c -o q6_recursion.exe 2>&1
"Q6 compile:`n$($w -join "`n")" | Out-File -Encoding utf8 compile_q6.txt
.\q6_recursion.exe | Out-File -Encoding utf8 output_q6.txt

# Task 11: stack depth tests at -O0 and -O2
& $gcc -std=c99 -Wall -Wextra -O0 stack_depth.c -o depth_O0.exe 2>&1 | Out-Null
& $gcc -std=c99 -Wall -Wextra -O2 stack_depth.c -o depth_O2.exe 2>&1 | Out-Null
$dLines = @("Stack Depth Tests (Windows default stack size ~2 MB):")
foreach ($cfg in @(
    @{ exe = ".\depth_O0.exe"; opt = "-O0"; mode = "rec" },
    @{ exe = ".\depth_O0.exe"; opt = "-O0"; mode = "tail" },
    @{ exe = ".\depth_O2.exe"; opt = "-O2"; mode = "tail" }
)) {
    foreach ($n in @(10000, 100000, 500000, 1000000)) {
        $p = Start-Process -FilePath $cfg.exe -ArgumentList "$($cfg.mode) $n" -NoNewWindow -Wait -PassThru -RedirectStandardOutput "tmp_depth_out.txt" -RedirectStandardError "tmp_depth_err.txt"
        $rawTxt = Get-Content tmp_depth_out.txt -Raw -ErrorAction SilentlyContinue
        $txt = if ($rawTxt) { $rawTxt.Trim() } else { "" }
        if ($p.ExitCode -eq 0) {
            $dLines += "$($cfg.opt) | $($cfg.mode.PadRight(4)) | n=$($n.ToString().PadLeft(7)) | PASS  | $txt"
        } else {
            $dLines += "$($cfg.opt) | $($cfg.mode.PadRight(4)) | n=$($n.ToString().PadLeft(7)) | CRASH | ExitCode=$($p.ExitCode) (0x$($p.ExitCode.ToString('X8')))"
        }
    }
}
Remove-Item tmp_depth_out.txt, tmp_depth_err.txt -ErrorAction SilentlyContinue
$dLines | Out-File -Encoding utf8 output_q6_depth.txt
Write-Host "Q6 done"
Pop-Location

# ---------------- Q7 ----------------
Write-Host "=== Building & Running Q7 ==="
Push-Location "$root\Q7_Performance_Analysis"
$w = & $gcc -std=c99 -Wall -Wextra -O2 q7_performance.c -o q7_performance.exe 2>&1
"Q7 compile:`n$($w -join "`n")" | Out-File -Encoding utf8 compile_q7.txt
.\q7_performance.exe | Out-File -Encoding utf8 output_q7.txt
Write-Host "Q7 done (exit=$LASTEXITCODE)"
Pop-Location

Write-Host "=== ALL DONE ==="

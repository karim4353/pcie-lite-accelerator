import subprocess, os, pytest, time
def test_quick_demo(tmp_path):
    # Run the demo in quick mode and expect out/summary.csv to exist
    p = subprocess.Popen(['bash','-lc','./tools/run_demo.sh --quick'], cwd=os.getcwd(), shell=False)
    time.sleep(3)
    p.terminate()
    assert os.path.exists('out/summary.csv') or os.path.exists('out/summary.csv')

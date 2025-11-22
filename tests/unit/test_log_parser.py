from python.utils.log_parser import parse_summary_csv
import os, pandas as pd, io, tempfile

def test_parse_summary_csv(tmp_path):
    p = tmp_path / 's.csv'
    p.write_text('words,time_s,throughput_MBps,pass\n1024,0.1,40.0,1\n')
    df = parse_summary_csv(str(p))
    assert df['words'].iloc[0]==1024

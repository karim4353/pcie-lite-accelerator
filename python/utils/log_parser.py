# Simple log parser for host & sim logs - extend as needed.
def parse_summary_csv(path):
    import pandas as pd
    return pd.read_csv(path)

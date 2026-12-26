# M3v7 historical post-processing
The author supplied the external-drive snapshot in PlotCampaignScript_historico.zip. ScriptsPlot/historical/PlotCampaignScript.py preserves its original bytes (143350 bytes, 2090 lines). Its SHA-256 is b98ff6c05f59ea6a825d6ac1be4398dea9846a873b56c9829f53aff533544016. The separate main snapshot in ns3-nr-mab-main.zip has SHA-256 17c2fce965df69b37f981dd73125b976a87f7eb4310b1c23faa316212637b288. The archive establishes the recovered revision. No execution-time hash was available.

From the repository root verify with
```sh
sha256sum ScriptsPlot/historical/PlotCampaignScript.py
```

Treat this as an archival artifact. Argument parsing occurs at module scope. The file contains historical local paths and legacy pandas calls. Review output paths before any isolated reproduction. Do not import it for analysis.

## Interpretation
- Lines 1007–1035 and 1150–1158 read energy without restricting columns and sum EnergyAdded by renamed IMSI. Lines 1215–1218 compute the positional throughput/energy ratio. Lines 1230–1234 use the ratio of means. The IP and PHY series do not carry a shared persistent UE key in the exported tables.
- Lines 951–964 and 1163–1187 produce a mean of retained rv values. Bwp-User averages identifiers. Neither statistic directly counts switching events.
- Lines 795–802 iterate settings before jobs. Lines 1181 and 1211–1214 normalize per-user count vectors. The previous summary remains as one column when processing the next setting. For a single campaign, let p_i be the exported vector, n_i the valid user count and p_prev the previous exported vector. Recover the current mean as p_i + (p_i − p_prev)/n_i, leaving the first vector unchanged. Verify order and counts before using this identity. Future implementations should reset dfMetricPieUser at the start of each setting.
- System counts pool retained records (1339–1344). Both paths emit panels in sequential column order (1650–1683). Under identical campaign ordering their panels correspond. Neither reports elapsed time in a mode.
- Lines 1804–1812 and 1853–1855 use the same CSV destination for both aggregation levels under a shared output directory and campaign count. Lines 2059–2060 schedule System before User in the All branch. Keep separate output names in future runs.

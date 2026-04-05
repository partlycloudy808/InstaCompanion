# Threat Model

## Goals
- Local-first operation
- No hidden telemetry
- No secret storage in QSettings
- Redacted log/report export

## Major risks
- privacy leakage through reports
- future network misuse
- unsafe dynamic content loading

## Controls
- no WebEngine in v1
- no plugin/script loading
- local-only defaults visible in UI

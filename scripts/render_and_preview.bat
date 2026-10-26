set SNAPSHOT_FILEPATH=./spath/snapshot

start /b python "./scripts/preview.py" "%SNAPSHOT_FILEPATH%" &
start "" "./spath.exe" "%~1" "%SNAPSHOT_FILEPATH%"

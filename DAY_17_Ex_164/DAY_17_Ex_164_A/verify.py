import itertools
import pathlib
import subprocess as s
import tempfile

names = ['UART', 'I2C', 'ADC', 'SENSOR', 'LOGGING', 'TELEMETRY', 'WATCHDOG']
base = ['gcc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Wconversion', '-Werror', '-Wundef']
sources = ['main.c', 'modules.c', 'system.c']

def definitions(bits):
    return [f'-DFEATURE_{n}={v}' for n, v in zip(names, bits)]

passed = failed = 0
for bits in itertools.product([0, 1], repeat=7):
    u, i, a, se, l, t, w = bits
    valid = not ((se and not (i and a)) or (l and not u) or (t and not (se and u)))
    p = s.run(base + definitions(bits) + ['-fsyntax-only'] + sources, capture_output=True, text=True)
    assert (p.returncode == 0) == valid, (bits, p.stderr)
    if valid:
        passed += 1
    else:
        failed += 1
print(f'All 128 flag combinations checked: {passed} accepted, {failed} rejected as expected')

with tempfile.TemporaryDirectory() as tmp:
    for mode, bits in [('all_enabled', [1]*7), ('all_disabled', [0]*7), ('default', [1,1,1,1,1,0,1])]:
        exe = str(pathlib.Path(tmp) / mode)
        s.run(base + definitions(bits) + ['-fsanitize=address,undefined', '-fno-sanitize-recover=all', '-no-pie'] + sources + ['-o', exe], check=True)
        output = s.check_output([exe], text=True)
        assert 'Feature Configuration Status: COMPLETED' in output
        assert f'Enabled Features : {sum(bits)}\n' in output
        assert f'Disabled Features: {7-sum(bits)}\n' in output
        symbols = {l.split()[-1] for l in s.check_output(['nm', '--defined-only', exe], text=True).splitlines() if l.split()}
        apis = [['UART_Init'], ['I2C_Init'], ['ADC_Init'], ['Sensor_Init','Sensor_Acquire'], ['Logger_Init','Logger_Run'], ['Telemetry_Init','Telemetry_Send'], ['Watchdog_Init','Watchdog_Refresh']]
        for enabled, group in zip(bits, apis):
            assert all((f in symbols) == bool(enabled) for f in group), (mode, group)
        pathlib.Path(mode + '_output.txt').write_text(output)
        if mode == 'all_enabled':
            order = ['UART initialized', 'I2C initialized', 'ADC initialized', 'Sensor initialized', 'Logger initialized', 'Telemetry initialized', 'Watchdog initialized']
            assert [output.index(x) for x in order] == sorted(output.index(x) for x in order)
        print(mode + ': compiled, ran with ASan/UBSan; module symbols matched feature flags')

for defs, diagnostic in [
    (['-DFEATURE_ADC=2'], 'Feature flags must be 0 or 1'),
    (['-DFEATURE_ADC=unknown'], 'unknown'),
    (['-DSENSOR_COUNT=10'], 'Invalid sensor count'),
    (['-DSENSOR_COUNT=0'], 'Invalid sensor count'),
    (['-DUART_BAUD_RATE=0'], 'Invalid UART baud rate'),
    (['-DUART_BAUD_RATE=-1'], 'Invalid UART baud rate'),
    (['-DFEATURE_UART=0'], 'LOGGING requires UART'),
    (['-DFEATURE_I2C=0'], 'SENSOR requires I2C and ADC'),
    (['-DFEATURE_ADC=0'], 'SENSOR requires I2C and ADC'),
    (['-DFEATURE_TELEMETRY=1', '-DFEATURE_SENSOR=0'], 'TELEMETRY requires SENSOR and UART')]:
    p = s.run(base + defs + ['-fsyntax-only', 'main.c'], capture_output=True, text=True)
    assert p.returncode and diagnostic in p.stderr, p.stderr
    print('Rejected:', ' '.join(defs))

s.run(base + ['-DFEATURE_SENSOR=0', '-DFEATURE_UART=0', '-DFEATURE_LOGGING=0', '-DSENSOR_COUNT=0', '-DUART_BAUD_RATE=0', '-fsyntax-only'] + sources, check=True)
print('Disabled UART and SENSOR parameters correctly ignored')

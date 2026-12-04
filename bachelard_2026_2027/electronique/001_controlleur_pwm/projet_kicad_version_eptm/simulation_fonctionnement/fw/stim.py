"""Génère le script gpsim : 5 voies PWM, période 11 ms (55 000 cycles à 5 MIPS)."""
def script(widths_us, name, rise_offsets_us=None, ncyc=300000, pic='26k22'):
    pins = {'STR':'portc2','THR':'portc1','AUX1':'portb2','AUX2':'portb1','AUX4':'portb0'}
    rise_offsets_us = rise_offsets_us or {k:0 for k in pins}
    L = [f'load s test_{pic}.cod', 'frequency 20000000']
    for k, p in pins.items():
        t0 = int(round(rise_offsets_us[k]*5)) + 2000
        t1 = t0 + int(round(widths_us[k]*5))
        L += ['stimulus asynchronous_stimulus', 'initial_state 0', 'start_cycle 0',
              'period 55000', f'{{ {t0}, 1, {t1}, 0 }}', f'name s_{k}', 'end',
              f'node n_{k}', f'attach n_{k} s_{k} {p}']
    L += ['node n_uart', 'attach n_uart portc6 portc7',
          f'break c {ncyc}', 'run',
          'nframes', 'w_s', 'w_t', 'w_a1', 'w_a2', 'w_a4', ] + [f'x {a:#x}' for a in list(range(0x20,0x2A))+list(range(0x30,0x3B))] + ['quit']
    open(name,'w').write('\n'.join(L)+'\n')

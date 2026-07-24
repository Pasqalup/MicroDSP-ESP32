# Generate biquad coefficients & pregain based on EqualizerAPO settings
import argparse
import math


def pregain_to_float(pregain_db):
    return 10 ** (pregain_db / 20.0)




def biquad_coefficients(filter_data, sample_rate=48000):
    import math

    typ = filter_data["type"]
    fc = filter_data["fc"]
    gain = filter_data["gain"]
    q = filter_data["q"]
    slope = filter_data["slope"]

    w0 = 2 * math.pi * fc / sample_rate
    sn = math.sin(w0)
    cs = math.cos(w0)

    A = 10 ** (gain / 40)

    if slope is not None:
        alpha = sn / 2 * math.sqrt(
            (A + 1 / A) * (1 / slope - 1) + 2
        )
    else:
        alpha = sn / (2 * q)

    beta = 2 * math.sqrt(A) * alpha

    if typ in ("LP", "LPQ"):
        b0 = (1 - cs) / 2
        b1 = 1 - cs
        b2 = (1 - cs) / 2

        a0 = 1 + alpha
        a1 = -2 * cs
        a2 = 1 - alpha

    elif typ in ("HP", "HPQ"):
        b0 = (1 + cs) / 2
        b1 = -(1 + cs)
        b2 = (1 + cs) / 2

        a0 = 1 + alpha
        a1 = -2 * cs
        a2 = 1 - alpha

    elif typ == "BP":
        b0 = alpha
        b1 = 0
        b2 = -alpha

        a0 = 1 + alpha
        a1 = -2 * cs
        a2 = 1 - alpha

    elif typ == "NO":
        b0 = 1
        b1 = -2 * cs
        b2 = 1

        a0 = 1 + alpha
        a1 = -2 * cs
        a2 = 1 - alpha

    elif typ == "AP":
        b0 = 1 - alpha
        b1 = -2 * cs
        b2 = 1 + alpha

        a0 = 1 + alpha
        a1 = -2 * cs
        a2 = 1 - alpha

    elif typ in ("PK", "PEQ"):
        b0 = 1 + alpha * A
        b1 = -2 * cs
        b2 = 1 - alpha * A

        a0 = 1 + alpha / A
        a1 = -2 * cs
        a2 = 1 - alpha / A

    elif typ in ("LS", "LSC"):
        b0 = A * ((A + 1) - (A - 1) * cs + beta)
        b1 = 2 * A * ((A - 1) - (A + 1) * cs)
        b2 = A * ((A + 1) - (A - 1) * cs - beta)

        a0 = (A + 1) + (A - 1) * cs + beta
        a1 = -2 * ((A - 1) + (A + 1) * cs)
        a2 = (A + 1) + (A - 1) * cs - beta

    elif typ in ("HS", "HSC"):
        b0 = A * ((A + 1) + (A - 1) * cs + beta)
        b1 = -2 * A * ((A - 1) + (A + 1) * cs)
        b2 = A * ((A + 1) + (A - 1) * cs - beta)

        a0 = (A + 1) - (A - 1) * cs + beta
        a1 = 2 * ((A - 1) - (A + 1) * cs)
        a2 = (A + 1) - (A - 1) * cs - beta

    else:
        raise ValueError(f"Unknown filter type: {typ}")

    return {
        "b0": b0 / a0,
        "b1": b1 / a0,
        "b2": b2 / a0,
        "a1": a1 / a0,
        "a2": a2 / a0,
        "z1": 0.0,
        "z2": 0.0,
    }
def biquad_to_cpp(biquad):
    return (
        f"    {{"
        f"{biquad['b0']:.9g}f, "
        f"{biquad['b1']:.9g}f, "
        f"{biquad['b2']:.9g}f, "
        f"{biquad['a1']:.9g}f, "
        f"{biquad['a2']:.9g}f, "
        f"0.0f, "
        f"0.0f"
        f"}},"
    )
def insert_filters_into_header(path, filter_lines):
    with open(path, "r") as f:
        content = f.read()

    # update for L R channels
    begin_marker = "//{{FILTERS L BEGIN}}"
    end_marker = "//{{FILTERS L END}}"

    begin = content.index(begin_marker) + len(begin_marker)
    end = content.index(end_marker)

    generated = "\n" + "\n".join(filter_lines) + "\n"

    content = content[:begin] + generated + content[end:]

    begin_marker = "//{{FILTERS R BEGIN}}"
    end_marker = "//{{FILTERS R END}}"

    begin = content.index(begin_marker) + len(begin_marker)
    end = content.index(end_marker)

    generated = "\n" + "\n".join(filter_lines) + "\n"

    content = content[:begin] + generated + content[end:]

    with open(path, "w") as f:
        f.write(content)
def insert_pregain_into_header(path, pregain_float):
    with open(path, "r") as f:
        content = f.readlines()
    # //{{PREGAIN GOES HERE}}
    begin_marker = "//{{PREGAIN GOES HERE}}"
    #ValueError: list.index(x): x not in list
    # replace next line after begin_marker with pregain_float
    begin = content.index(begin_marker + "\n") + 1
    generated = f"    {pregain_float:.9g}f\n"
    content = content[:begin] + [generated] + content[begin+1:]
    with open(path, "w") as f:
        f.write("".join(content))
# tage args for input file
if __name__ == '__main__':
    parser = argparse.ArgumentParser(description='Generate biquad coefficients & pregain based on EqualizerAPO settings')
    parser.add_argument('input_file', type=str, help='Path to the EqualizerAPO config file')
    args = parser.parse_args()

    equalizerapo_file = args.input_file

    with open(equalizerapo_file, 'r') as f:
        lines = f.readlines()
    lines = [line.strip() for line in lines if line.strip() and not line.startswith('#')]
    pregain_line = next((line for line in lines if line.startswith('Preamp:')), None)
    if pregain_line:
        pregain_db = float(pregain_line.split()[1].strip())
        pregain_float = pregain_to_float(pregain_db)
        insert_pregain_into_header("filters.h", pregain_float)
        print(f'Pregain: {pregain_float:.6f}')
    else:
        print('No pregain found in the config file.')
    eq_lines = [line for line in lines if line.startswith('Filter')]
    filters = []
    for eq_line in eq_lines:
        parts = eq_line.split()

        typ = parts[parts.index("ON") + 1]

        fc = float(parts[parts.index("Fc") + 1])
        gain = float(parts[parts.index("Gain") + 1])

        q = None
        slope = None

        if "Q" in parts:
            q = float(parts[parts.index("Q") + 1])

        elif typ in ("LP", "HP"):
            q = 0.7071

        elif typ in ("LS", "HS"):
            slope = 0.9

        elif typ in ("LSC", "HSC"):
            # If the token after the type is followed by "dB",
            # it is a slope; otherwise it is a Q.
            type_index = parts.index(typ)

            if (
                type_index + 2 < len(parts)
                and parts[type_index + 2] == "dB"
            ):
                slope = float(parts[type_index + 1])
            else:
                q = float(parts[type_index + 1])

        filter_data = {
            "type": typ,
            "fc": fc,
            "gain": gain,
            "q": q,
            "slope": slope,
        }
        filters.append(filter_data)

    filter_lines = []
    for filter_data in filters:
        biquad = biquad_coefficients(filter_data)
        cpp_code = biquad_to_cpp(biquad)
        filter_lines.append(cpp_code)
    insert_filters_into_header("filters.h", filter_lines)

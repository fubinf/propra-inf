import warnings

ABSOLUTER_NULLPUNKT = -273.15  # in °C


class TemperaturFehler(ValueError):
    """Ungültige Temperaturangabe; das Attribut eingabe enthält die beanstandete Eingabe."""

    def __init__(self, meldung, eingabe):
        super().__init__(meldung)
        self.eingabe = eingabe


def parse_temperatur(text):
    """
    Wandelt eine Temperaturangabe wie "21.5C" oder "70F" in Grad Celsius um.
    Erlaubte Einheiten sind C (Celsius) und F (Fahrenheit).
    """
    text = text.strip()
    if text == "":
        raise TemperaturFehler("leere Eingabe", text)
    zahl, einheit = text[:-1], text[-1]
    if einheit not in ("C", "F"):
        raise TemperaturFehler(f"unbekannte Einheit: {einheit!r}", text)
    try:
        wert = float(zahl)
    except ValueError:
        raise TemperaturFehler(f"keine Zahl: {zahl!r}", text)
    if einheit == "F":
        celsius = (wert - 32) * 5 / 9
    else:
        celsius = wert
    if celsius < ABSOLUTER_NULLPUNKT:
        raise TemperaturFehler(f"unter dem absoluten Nullpunkt: {celsius} °C", text)
    if celsius > 100:
        warnings.warn(f"ungewöhnlich hohe Temperatur: {celsius} °C")
    return celsius

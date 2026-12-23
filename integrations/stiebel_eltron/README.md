# Stiebel Eltron and Tecalor

## Before you start

You need the maker's gateway *ISG web* or *ISG plus* with the Modbus software. Enter the gateway's address. This is for heat pumps with a WPM controller; the ventilation units LWZ have other registers.

## Compared with Home Assistant

Home Assistant's *STIEBEL ELTRON* integration covers the LWZ, and the community's *Stiebel Eltron ISG* both. This one covers WPM, one heating circuit and the first heat pump, and leaves out SG Ready and cooling. Change settings with care: a heat pump answers slowly, and small steps are best. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.

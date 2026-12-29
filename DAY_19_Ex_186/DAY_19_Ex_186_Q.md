Exercise 186 — Capstone: Transactional Telemetry Receiver

Objective: 
	Integrate all Day 19 concepts into a modular binary packet receiver that updates configuration only after complete validation.


	Incoming UART byte stream
				|
	Bounded frame collection
				|
	Byte unescaping
				|
	Version, length and CRC validation
				|
	Sequence number validation
				|
	TLV configuration decoding
				|
	Transactional configuration commit
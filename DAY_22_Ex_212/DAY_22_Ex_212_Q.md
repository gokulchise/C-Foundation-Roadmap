Exercise 212 — Guard Bytes and Bounded Encoder Tests

Objective: 
	Verify that a binary packet encoder never writes outside its permitted buffer.

	A5		AA		12 		34 		8C 		A5 
Guard byte 			Encoded packet  		Guard byte 

Explanation: 
	Place known values around the writable buffer and verify that those values remain unchanged. The actual tests cover buffer capacities from 0 to 8 bytes.
Exercise 193 — Single-Producer Single-Consumer Atomic Ring Buffer

Objective: 
	Develop a bounded concurrent FIFO for transferring data between one producer and one consumer.


				 -
				[0]
				
			 -		 -
			[7]		[1]
Head ->	 -				10 --> Tail 
		[6] 			[2]
			Ring buffer 
			  8 slots 
			
			40		20
			[5]		[3]
				30
				[4]
		
			
- Tail identifies the next readable slot. 
- Head identifies the next writable slot.

from scapy.all import rdpcap, Ether, IP, TCP, UDP

packets = rdpcap("17.pcapng")

for p in packets:
    if Ether in p:
        print("Ethernet:", p[Ether].src, "->", p[Ether].dst)
    if IP in p:
        print("IP:", p[IP].src, "->", p[IP].dst)
    if TCP in p:
        print("TCP:", p[TCP].sport, "->", p[TCP].dport)
    if UDP in p:
        print("UDP:", p[UDP].sport, "->", p[UDP].dport)


# pip install scapy

# from scapy.all import rdpcap, Ether, IP, TCP, UDP
# packets = rdpcap("17.pcapng")

# for packet in packets:
#     print("\n" + "=" * 50)

#     if Ether in packet:
#         eth = packet[Ether]
#         print("ETHERNET")
#         print("Source MAC      :", eth.src)
#         print("Destination MAC :", eth.dst)
#         print("Type            :", hex(eth.type))

#     if IP in packet:
#         ip = packet[IP]
#         print("\nIP")
#         print("Source IP       :", ip.src)
#         print("Destination IP  :", ip.dst)
#         print("Version         :", ip.version)
#         print("Header Length   :", ip.ihl * 4, "bytes")
#         print("TTL             :", ip.ttl)
#         print("Protocol        :", ip.proto)
#         print("Total Length    :", ip.len)

#     if TCP in packet:
#         tcp = packet[TCP]
#         print("\nTCP")
#         print("Source Port     :", tcp.sport)
#         print("Destination Port:", tcp.dport)
#         print("Sequence Number :", tcp.seq)
#         print("Acknowledgment  :", tcp.ack)
#         print("Flags           :", tcp.flags)
#         print("Header Length   :", tcp.dataofs * 4, "bytes")

#     if UDP in packet:
#         udp = packet[UDP]
#         print("\nUDP")
#         print("Source Port     :", udp.sport)
#         print("Destination Port:", udp.dport)
#         print("Length          :", udp.len)
#         print("Checksum        :", udp.chksum)
        

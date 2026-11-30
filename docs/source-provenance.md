# Source provenance

This repository was reconstructed from 14 privately supplied assessment PDFs. The PDFs remain outside the repository and are excluded by `.gitignore`. Personal names, registration details, faculty details, hostnames, MAC addresses, private interface data, and assessment screenshots were not copied into the public material.

## Version reconciliation

| Assessment set | Compared versions | Repository decision |
| --- | --- | --- |
| Assessment 1 | Three named Assessment 1 versions plus the image-only `acessment 5` export | Used the 39-page complete version for Linux commands, Packet Tracer, noiseless protocols, and noisy-channel ARQ. The image-only export duplicates the protocol pages. |
| Assessment 2 | Five versions, including a compressed copy | Used the 40-page final version's combined Hamming, checksum, and CRC programs. Earlier partial and duplicate implementations were not published separately. |
| Assessment 3 | Two versions | Used the 14-page version containing classification, mask calculations, and scenario-based allocation. |
| Assessment 8 | Two versions with the same extracted content | Kept one server, one error client, and one timing client. A repeated client block was removed. |
| Assessment 9 | One version | Recovered the three PowerShell packet-analysis scripts. |

Nine redundant or partial document versions were collapsed into five canonical assessment content sets. Two repeated code blocks were specifically removed: a Go-Back-N implementation previously placed under a Stop-and-Wait heading, and the duplicated XML-RPC error client.

## Missing source artifacts

- No Packet Tracer `.pkt` project was supplied.
- No Wireshark `.pcap` or `.pcapng` capture was supplied.
- No standalone topology configuration files were supplied.
- The image-only assessment export contains no extractable text, but its visible program pages duplicate the complete Assessment 1 material.

No topic, protocol, algorithm, or project outside the supplied assessments has been added.

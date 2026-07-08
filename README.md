# Sentinel-CAT
Log Analysis and Threat Detection Tool

Sentinel-CAT is a lightweight log analysis tool designed to help security analysts identify warnings and critical threats inside system log files. The tool scans logs line by line, detects issues based on specific keywords, and generates clear alerts and detailed reports to support blue team operations.

Features
Log Scanning
The tool analyzes log files line by line and detects issues using keyword-based matching. It identifies two severity levels:

warning: medium severity

critical: high severity

Alert System
Sentinel-CAT provides visual alerts with color-coded messages based on severity. It also plays an audible alert when a critical issue is detected. This helps analysts quickly notice important events.

Reporting
The tool generates detailed reports that include:

timestamp of the detected issue

severity level

error message
Reports can be filtered by severity, allowing the user to view only warning or only critical reports when needed.

User Interface
The interactive interface is designed to be simple and easy to use. It allows beginners and professionals to benefit from the tool without requiring advanced technical knowledge.

Blue Team Support
Sentinel-CAT assists blue team members by improving visibility into system events, helping them detect threats early, understand issues clearly, and respond more effectively. It also supports learning and training by providing readable reports that explain the problem.

Strengths of the Project
Built using both C and C++, demonstrating strong understanding of low-level programming and system behavior.

Includes both visual and audible alert mechanisms, which are uncommon in beginner-level tools.

Provides clear severity classification that mirrors real SOC workflows.

Generates human-readable reports that are useful for incident response.

Offers a simple and accessible user interface suitable for a wide range of users.

Shows practical understanding of blue team operations and log analysis.

Includes a forward-looking development roadmap, demonstrating engineering thinking and long-term planning.

Future Improvements
Contextual Analysis Algorithm
Instead of relying only on keywords, the tool could analyze the structure and behavior of each log line to detect suspicious activity. This can be supported by an internal database of known patterns.

Internal Database
Store common error patterns, frequent issues, and recommended solutions for faster detection and response.

Automatic Remediation Suggestions
When an issue is detected, the tool could suggest the appropriate fix and optionally include the solution in the report.

JSON Report Export
Allow exporting reports in JSON format for easier sharing with security teams or integration with other tools.

Self-Learning Capability
The tool could learn from previous logs to improve its detection accuracy and solution recommendations.

Intelligent Classification System
Analyze event sequences and repetition patterns to identify suspicious behavior more accurately.

Project Structure
كتابة تعليمات برمجية
SentinelCAT/
    sentinel.c
    cat_ui.cpp
    Makefile
    test_log.txt
How to Run
كتابة تعليمات برمجية
make
./sentinel_cat test_log.txt

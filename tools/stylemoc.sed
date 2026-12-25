s/\s*M_STYLE_ATTRIBUTE\s*\(\s*(\w+:*\w*)\s*,\s*(\w+)\s*,\s*(\w+)\s*\)\s*/    Q_PROPERTY(\1 \2 READ \2 WRITE set\3)/
s/\s*M_STYLE_PTR_ATTRIBUTE\s*\(\s*(\w+:*\w*\s*\*+)\s*,\s*(\w+)\s*,\s*(\w+)\s*\)\s*/    Q_PROPERTY(const \1 \2 READ \2 WRITE set\3)/

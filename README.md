# machete

**Embedded key lookups and other stuff**

## Overview

_Machete_ is a local `db-as-a-file` tool for managing key-value records.

## File Format

### Database Header (metadata)

#### Development Plan

**Phase 1**

1. Append-only log of key-value pairs. Each record is `[key-len][val_len][key][val]`
2. In-mem index (hash map)
3. Compaction by rewrite without overwritten/deleted records


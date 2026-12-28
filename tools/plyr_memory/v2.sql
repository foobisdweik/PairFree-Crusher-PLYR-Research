CREATE INDEX by_kind ON records(kind,id);
CREATE INDEX by_source ON records(source);
CREATE VIEW addresses AS
 SELECT id,kind,subsystem,
 CASE WHEN lower(id) LIKE '%:slave:%' THEN 'Slave'
      WHEN lower(id) LIKE '%:dongle:%' THEN 'Dongle'
      WHEN lower(id) LIKE '%:master:%' OR instr(substr(id,instr(id,':')+1),':')=0 THEN 'Master'
 END AS target,upper(substr(id,-8)) AS address
 FROM nodes WHERE kind IN ('ram','flash','tbl','fn') AND substr(id,-9,1)=':'
 AND substr(id,-8) NOT GLOB '*[^A-Fa-f0-9]*';
CREATE TABLE journal_applied(name TEXT PRIMARY KEY);
PRAGMA user_version=2;

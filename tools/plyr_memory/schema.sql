CREATE TABLE nodes(
 id TEXT PRIMARY KEY, title TEXT NOT NULL, subsystem TEXT NOT NULL,
 heading TEXT NOT NULL, line INTEGER, source TEXT NOT NULL,
 kind TEXT GENERATED ALWAYS AS (substr(id,1,instr(id,':')-1)) VIRTUAL
);
CREATE TABLE records(
 id INTEGER PRIMARY KEY, fingerprint TEXT UNIQUE NOT NULL,
 kind TEXT NOT NULL, subject TEXT REFERENCES nodes, dst TEXT REFERENCES nodes,
 field TEXT, value TEXT, scope TEXT, text TEXT NOT NULL, tags TEXT NOT NULL,
 source TEXT NOT NULL, session TEXT, created REAL NOT NULL,
 resolves INTEGER REFERENCES records
);
CREATE INDEX subjects ON records(subject,field,scope);
CREATE INDEX destinations ON records(dst);
CREATE INDEX resolutions ON records(resolves);
CREATE VIEW links AS SELECT * FROM records WHERE dst IS NOT NULL;
CREATE VIEW conflicts AS
 SELECT subject,field,scope,count(DISTINCT value) AS variants,group_concat(id) AS ids
 FROM records WHERE field IS NOT NULL AND value IS NOT NULL
 GROUP BY subject,field,scope HAVING count(DISTINCT value)>1;
CREATE VIEW outstanding AS SELECT * FROM records r WHERE kind='open'
 AND NOT EXISTS (SELECT 1 FROM records c WHERE c.resolves=r.id);
CREATE TABLE snapshot(id INTEGER PRIMARY KEY CHECK(id=1), graph TEXT, stream TEXT);
CREATE TABLE sources(path TEXT, digest TEXT, bytes INTEGER, modified INTEGER, PRIMARY KEY(path,digest));
CREATE TABLE cursors(path TEXT PRIMARY KEY, inode INTEGER, offset INTEGER, modified INTEGER);
CREATE TABLE frames(path TEXT, offset INTEGER, time REAL, direction TEXT, hex TEXT, error TEXT,
 PRIMARY KEY(path,offset));
CREATE INDEX frame_time ON frames(time);
CREATE VIRTUAL TABLE search USING fts5(subject,body,source, tokenize='unicode61');
CREATE TRIGGER index_record AFTER INSERT ON records BEGIN
 INSERT INTO search(rowid,subject,body,source) VALUES(new.id,new.subject,
 new.kind||' '||coalesce(new.dst,'')||' '||new.text||' '||coalesce(new.scope,''),new.source);
END;
CREATE TABLE metadata(key TEXT PRIMARY KEY, value TEXT);
PRAGMA user_version=1;

-- Mentions provide navigation only. An agent mentioning two nodes is not a firmware link.
CREATE TABLE mentions(
 node TEXT REFERENCES nodes, record INTEGER REFERENCES records,
 PRIMARY KEY(node,record)
);
CREATE TABLE attributes(
 node TEXT REFERENCES nodes, record INTEGER REFERENCES records,
 field TEXT, value TEXT, scope TEXT,
 PRIMARY KEY(node,record,field,value)
);
CREATE INDEX by_field ON attributes(node,field,scope);
PRAGMA user_version=3;

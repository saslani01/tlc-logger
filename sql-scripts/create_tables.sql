create table session (
  id text primary key,
  station text not null,
  signed_in timestamptz not null,
  signed_out timestamptz not null
);

create table help_session (
  id bigint generated always as identity primary key,
  session_id text not null references session(id) on delete cascade,
  req_time timestamptz not null,
  start_time timestamptz, -- NULL if cancelled
  tutor text, -- NULL if cancelled
  end_time timestamptz not null
);

create index on help_session(session_id);

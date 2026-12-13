-- turn on RLS
alter table public.session enable row level security;
alter table public.help_session enable row level security;

-- The device's only way in. One call is one transaction: all rows or none.
create or replace function public.write_session(
  p_id text, p_station text, p_signed_in bigint, p_signed_out bigint, p_help jsonb
) returns void
language sql
security definer
set search_path = ''
as $$
  insert into public.session (id, station, signed_in, signed_out)
  values (p_id, p_station, to_timestamp(p_signed_in), to_timestamp(p_signed_out));

  insert into public.help_session (session_id, req_time, start_time, tutor, end_time)
  select p_id, to_timestamp(h.req_time), to_timestamp(nullif(h.start_time, 0)),
         nullif(h.tutor, ''), to_timestamp(h.end_time)
  from jsonb_to_recordset(p_help) as h (req_time bigint, start_time bigint, tutor text, end_time bigint);
$$;

grant execute on function public.write_session to anon;

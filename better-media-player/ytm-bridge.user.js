// ==UserScript==
// @name         Better Media Player - YouTube Music Bridge
// @namespace    https://github.com/windhawk-mods/better-media-player
// @version      1.0.1
// @description  Pushes live YouTube Music Up Next Queue and lyrics to the Better Media Player Windhawk mod on 127.0.0.1:29741
// @match        https://music.youtube.com/*
// @grant        GM_xmlhttpRequest
// @connect      127.0.0.1
// ==/UserScript==

(function () {
  'use strict';

  const BRIDGE_URL = 'http://127.0.0.1:29741/ytm';
  let lastPayloadHash = '';
  // The lyrics on the page and the track they appeared for.
  let pageLyrics = '';
  let pageLyricsTrack = '';

  function parseDurationText(str) {
    if (!str) return 0;
    const parts = str.trim().split(':').map(Number);
    if (parts.some(isNaN)) return 0;
    if (parts.length === 2) return parts[0] * 60 + parts[1];
    if (parts.length === 3) return parts[0] * 3600 + parts[1] * 60 + parts[2];
    return 0;
  }

  function readQueue() {
    const items = [];
    const nodes = document.querySelectorAll('ytmusic-player-queue #contents > ytmusic-player-queue-item');
    nodes.forEach((node, idx) => {
      if (items.length >= 40) return;
      const titleEl = node.querySelector('.song-title');
      const bylineEl = node.querySelector('.byline');
      const durEl = node.querySelector('.duration');
      const title = titleEl ? titleEl.textContent.trim() : '';
      if (!title) return;
      items.push({
        index: idx,
        title,
        artist: bylineEl ? bylineEl.textContent.trim() : '',
        duration: durEl ? durEl.textContent.trim() : '',
        current: node.hasAttribute('selected'),
      });
    });
    return items;
  }

  function readVisibleLyrics() {
    // 1. Timed lyrics if YT Music renders synced lines
    const timedNodes = document.querySelectorAll('ytmusic-player-page ytmusic-timed-lyrics-renderer .lyrics-line, ytmusic-player-page ytmusic-element-renderer [data-time-ms]');
    if (timedNodes && timedNodes.length > 0) {
      const out = [];
      timedNodes.forEach((el) => {
        const text = el.textContent ? el.textContent.trim() : '';
        const msAttr = el.getAttribute('data-time-ms');
        const timeSec = msAttr ? Number(msAttr) / 1000 : -1;
        if (text) out.push({ time: isNaN(timeSec) ? -1 : timeSec, text });
      });
      if (out.length > 0) return out;
    }

    // 2. Plain LyricFind / Musixmatch description shelf when Lyrics tab is loaded.
    // Artist pages, album pages and the Related tab show descriptions in the same element.
    const shelves = document.querySelectorAll('ytmusic-player-page ytmusic-description-shelf-renderer .description');
    for (const shelf of shelves) {
      const tab = shelf.closest('[page-type]');
      if (tab && !tab.getAttribute('page-type').includes('LYRICS')) continue;
      const lines = shelf.textContent
        .split('\n')
        .map((l) => l.trim())
        .filter(Boolean)
        .map((text) => ({ time: -1, text }));
      if (lines.length > 2) return lines;
    }
    return [];
  }

  // The page keeps the lyrics of the previous song until its Lyrics tab loads again,
  // so lyrics only count for the track they first appeared with.
  function readLyricsOf(track) {
    const lines = readVisibleLyrics();
    if (!lines.length) return lines;
    const text = JSON.stringify(lines);
    if (text !== pageLyrics) {
      pageLyrics = text;
      pageLyricsTrack = track;
    }
    return pageLyricsTrack === track ? lines : [];
  }

  function handleBridgeCommand(cmd) {
    if (!cmd || !cmd.action) return;
    if (cmd.action === 'playIndex' && typeof cmd.index === 'number') {
      const nodes = document.querySelectorAll('ytmusic-player-queue #contents > ytmusic-player-queue-item');
      const target = nodes[cmd.index];
      if (target) {
        const playBtn = target.querySelector('ytmusic-play-button-renderer, #play-button, .left-items');
        if (playBtn) playBtn.click();
        else target.click();
      }
    }
  }

  function tick() {
    const bar = document.querySelector('ytmusic-player-bar');
    const video = document.querySelector('video');
    if (!bar || !video) return;

    const titleEl = bar.querySelector('.title.ytmusic-player-bar');
    const artistEl = bar.querySelector('.byline.ytmusic-player-bar');
    const title = titleEl ? titleEl.textContent.trim() : '';
    if (!title) return;

    let artist = '';
    if (artistEl) {
      const firstLink = artistEl.querySelector('a');
      artist = firstLink ? firstLink.textContent.trim() : artistEl.textContent.split('•')[0].trim();
    }

    const timeInfo = bar.querySelector('.time-info');
    let duration = isFinite(video.duration) && video.duration > 0 ? video.duration : 0;
    if (!duration && timeInfo) {
      const parts = timeInfo.textContent.split('/');
      if (parts.length === 2) duration = parseDurationText(parts[1]);
    }

    const artEl = bar.querySelector('img.image, .thumbnail-image-wrapper img');
    const artworkUrl =
      artEl && artEl.src && artEl.src.startsWith('http') ? artEl.src : '';

    const payload = {
      title,
      artist,
      artworkUrl,
      playing: !video.paused,
      position: isFinite(video.currentTime) ? video.currentTime : 0,
      duration,
      queue: readQueue(),
      lyrics: readLyricsOf(title + '\n' + artist),
    };

    const json = JSON.stringify(payload);
    // Avoid spamming identical payloads unless playing state or queue changed; poll every 2.5s max
    if (json === lastPayloadHash) return;
    lastPayloadHash = json;

    // Not delivered (the mod was not running yet): send it again next time.
    const resend = () => {
      lastPayloadHash = '';
    };
    GM_xmlhttpRequest({
      method: 'POST',
      url: BRIDGE_URL,
      headers: { 'Content-Type': 'application/json' },
      data: json,
      timeout: 1200,
      onload(res) {
        if (res.status === 200 && res.responseText) {
          try {
            handleBridgeCommand(JSON.parse(res.responseText));
          } catch (_) {}
        }
      },
      onerror: resend,
      ontimeout: resend,
    });
  }

  setInterval(tick, 1800);
})();
